#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorrangedmovement.h"
#include "game/ai/combat/combatbehaviorrangedmovement.local.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#include "game/ai/combat/combatpath.h"
#endif

extern SettingT<GameSettingCollection> fCombatCheckRangedTargetInitialUpdateTime;
extern SettingT<GameSettingCollection> fCombatRangedMovementInitialDelayTime;
extern BSFixedString CombatMovementResource;

CombatBehaviorTreeRangedMovement::CombatBehaviorTreeRangedMovement() : CombatBehaviorTree("RangedMovement") {}

void CombatBehaviorTreeRangedMovement::Initialize() {
    CreateTree(
        AddNode("Ranged Movement Context", CreateContext<CombatBehaviorContextRangedMovement>())[
            AddNode("Ranged Movement Sequence", CreateObject<CombatBehaviorSequence>())[
                AddValueNode("Wait To Draw Weapon",
                    !CreateExpression<Actor>(&ActorState::IsDrawingWeapon),
                    CreateObject<CombatBehaviorWaitForCondition>()),
                AddNode("Initial Ranged Movement Delay", CreateObject<CombatBehaviorIdle>(fCombatRangedMovementInitialDelayTime.Float())),
                AddNode("Ranged Movement Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Ranged Movement Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Use Cover", CreateLink("UseCover")),
                        AddNode("Find Attack Location", CreateLink("FindAttackLocation")),
                        AddNode("Ranged Movement Sequence", CreateObject<CombatBehaviorSequence>())[
                            AddNode("Ranged Movement Primary Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                                AddConditionalSelectorNode("Maintain Optimal Range Selector",
                                    CreateExpression<CombatBehaviorContextRangedMovement>(&CombatBehaviorContextRangedMovement::CheckOutOfRange),
                                    CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                                    AddNode("Maintain Optimal Range", CreateObject<CombatBehaviorMaintainOptimalRange>()),
                                    AddNode("Acquire Optimal Range", CreateObject<CombatBehaviorAcquireOptimalRange>())
                                ],
                                AddNode("Ranged Movement Secondary Selector",
                                    CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector>>())[
                                    AddValueNodeF("Strafe",
                                        CreateExpression(CombatAIFormulas::CalcStrafeChance, Attacker, Target),
                                        CreateObject<CombatBehaviorStrafe>()),
                                    AddValueNodeF("Adjust Range",
                                        CreateExpression(CombatAIFormulas::CalcAdjustRangeChance, Attacker),
                                        CreateObject<CombatBehaviorAdjustRange>())
                                ],
                                AddNode("Force Success", CreateObject<CombatBehaviorForceSuccess>())
                            ],
                            AddNode("Change Movement Resource Priority",
                                CreateObject<CombatBehaviorChangeResourcePriority>(CombatMovementResource, CombatBehaviorResource::LOW))[
                                AddNode("Ranged Movement Idle Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                                    AddRandomNode("Crouch",
                                        CreateExpression(CombatAIFormulas::CalcCrouchChance, Attacker),
                                        CreateObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>()),
                                    AddNode("Wait",
                                        CreateObject<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>(CreateExpression(CombatAIFormulas::CalcRangedMovementWaitTime, Attacker)))
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeRangedMovement RangedMovementTree;

void CombatBehaviorContextRangedMovement::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

void CombatBehaviorContextRangedMovement::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextRangedMovement>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorContextRangedMovement::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorContext<CombatBehaviorContextRangedMovement>::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

void CombatBehaviorStrafe::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorStrafe::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

#ifdef BETAVERSION
void CombatBehaviorStrafe::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorCrouch::Update() {
    if (AITimer::QTimer() - CrouchTimer.QStartTime() >= CrouchTimer.QTargetTime())
        CombatBehaviorController::QCurrentThread()->Ascend();
}

void CombatBehaviorCrouch::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CrouchTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCrouch::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CrouchTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorCheckRangedTarget::Enter() {
    UpdateTimer.Reset(fCombatCheckRangedTargetInitialUpdateTime.Float());
}

void CombatBehaviorCheckRangedTarget::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCheckRangedTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    UpdateTimer.LoadGame(apLoadGameBuffer);
}

#ifdef BETAVERSION
void CombatBehaviorMaintainOptimalRange::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorAcquireOptimalRange::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CheckPathTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorAcquireOptimalRange::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CheckPathTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorAdjustRange::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorAdjustRange::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

#ifdef BETAVERSION
void CombatBehaviorAdjustRange::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif
