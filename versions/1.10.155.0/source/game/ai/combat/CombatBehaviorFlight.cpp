#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorflight.h"
#include "game/ai/combat/combatbehaviorflight.local.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

bool ShouldAttackerTakeOff(Actor *apAttacker);
bool CanAttackTarget(Actor *apAttacker, Actor *apTarget);
extern SettingT<GameSettingCollection> fCombatLandingZoneDistance;
extern SettingT<GameSettingCollection> fCombatLandingSearchDistance;

CombatBehaviorTreeFlight::CombatBehaviorTreeFlight() : CombatBehaviorTree("Flight") {}

bool CanAttackTarget(Actor *apAttacker, Actor *apTarget) {
    return apAttacker->QCombatController()->CheckMovement(apTarget->GetWorldLocation(), 0.0f);
}

void CombatBehaviorTreeFlight::Initialize() {
    CreateTree(
        AddNode("Flight Sequence", CreateObject<CombatBehaviorSequence>())[
            AddConditionalSequenceNode("Takeoff", CreateExpression(ShouldAttackerTakeOff, Attacker), CreateObject<CombatBehaviorTakeoff>()),
            AddNode("!Flight Selector", CreateObject<CombatBehaviorDynamicSelector<ConditionalChildSelector>>(1.0f))[
                AddValueNode("Flight Repeat", CreateExpression<Actor>(&Actor::CanFly), CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Attack Sequence Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddConditionalSelectorNode("Orbit Distant",
                            !CreateExpression(CanAttackTarget, Attacker, Target),
                            CreateObject<CombatBehaviorOrbitDistant>()),
                        AddConditionalSelectorNode("Attack Sequence",
                            CreateExpression<Actor>(&ActorState::GetFlyState) == FLY_STATE_CRUISING,
                            CreateObject<CombatBehaviorSequence>())[
                            AddNode("Orbit", CreateObject<CombatBehaviorOrbit>()),
                            AddNode("Attack Selector", CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>())[
                                AddValueNodeF("Ground Attack",
                                    CreateExpression(CombatAIFormulas::CalcGroundAttackChance, Attacker),
                                    CreateObject<CombatBehaviorGroundAttack>()),
                                AddValueNodeF("Hover",
                                    CreateExpression(CombatAIFormulas::CalcHoverChance, Attacker),
                                    CreateObject<CombatBehaviorHover>()),
                                AddValueNodeF("Dive Bomb",
                                    CreateExpression(CombatAIFormulas::CalcDiveBombChance, Attacker),
                                    CreateObject<CombatBehaviorDiveBomb>()),
                                AddValueNodeF("Perch Attack",
                                    CreateExpression(CombatAIFormulas::CalcPerchAttackChance, Attacker),
                                    CreateObject<CombatBehaviorPerchAttack>()),
                                AddValueNodeF("Flying Attack",
                                    CreateExpression(CombatAIFormulas::CalcFlyingAttackChance, Attacker),
                                    CreateObject<CombatBehaviorFlyingAttack>())
                            ]
                        ]
                    ]
                ],
                AddValueNode("Leave Perch",
                    CreateExpression<Actor>(&ActorState::GetFlyState) == FLY_STATE_PERCHING,
                    CreateObject<CombatBehaviorTakeoff>()),
                AddValueNode("Crash Land Sequence",
                    CreateExpression<Actor>(&ActorState::GetFlying),
                    CreateObject<CombatBehaviorSequence>())[
                    AddNode("Wait for Cruise Repeat", CreateObject<CombatBehaviorRepeat>(CombatBehaviorRepeat::FAILURE))[
                        AddCondition("Wait for Cruise", CreateExpression<Actor>(&ActorState::GetFlyState) == FLY_STATE_CRUISING)
                    ],
                    AddNode("Land Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Land", CreateObject<CombatBehaviorLand>(fCombatLandingZoneDistance.Float())),
                        AddNode("Land Nearby", CreateObject<CombatBehaviorLandNearby>(fCombatLandingSearchDistance.Float())),
                        AddNode("Land Far", CreateObject<CombatBehaviorLand>()),
                        AddNode("Wait to Land", CreateObject<CombatBehaviorOrbit>())
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeFlight FlightTree;

DiveBombPathController::DiveBombPathController() {}

DiveBombPathController::DiveBombPathController(BSPointerHandle<Actor> ahTarget) : hTarget(ahTarget) {}

namespace {

AutoRegisterCombatObject<DiveBombPathController> registerDiveBombPathController;

}  // namespace

void DiveBombPathController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
}

void DiveBombPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hTarget);
}

void CombatBehaviorDiveBomb::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorDiveBomb::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
}

#ifdef BETAVERSION
void CombatBehaviorDiveBomb::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorHover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    HoverTimer.SaveGame(apSaveGameBuffer);
    StrafeTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorHover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatTrackTargetAimController *>(pLoad2);
    HoverTimer.LoadGame(apLoadGameBuffer);
    StrafeTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorOrbit::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    OrbitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorOrbit::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    OrbitTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorGroundAttack::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spDisableActionController);
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorGroundAttack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spDisableActionController = static_cast<CombatDisableActionController *>(pLoad2);
    WaitTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorPerchAttack::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spDisableActionController);
    WaitTimer.SaveGame(apSaveGameBuffer);
    CheckTargetTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorPerchAttack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spDisableActionController = static_cast<CombatDisableActionController *>(pLoad2);
    WaitTimer.LoadGame(apLoadGameBuffer);
    CheckTargetTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorLand::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spDisableActionController);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
}

void CombatBehaviorLand::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spDisableActionController = static_cast<CombatDisableActionController *>(pLoad2);
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
}

#ifdef BETAVERSION
void CombatBehaviorLand::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorFlyingAttack::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spTargetSelector);
    CombatObject::Save(apSaveGameBuffer, spDisableActionController);
    CheckTargetTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation), 0);
}

void CombatBehaviorFlyingAttack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spTargetSelector);
    CombatObject::Load(apLoadGameBuffer, spDisableActionController);
    CheckTargetTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&TargetLocation, sizeof(TargetLocation));
}

#ifdef BETAVERSION
void CombatBehaviorFlyingAttack::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorOrbitDistant::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorOrbitDistant::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
}

#ifdef BETAVERSION
void CombatBehaviorOrbitDistant::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif
