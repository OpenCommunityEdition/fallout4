#include "bscore/bscoremath.h"
#include "bscore/bsttuple.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflee.h"
#include "game/ai/combat/combatbehaviorflee.local.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatFleePanicChance;
TESObjectREFR *GetPlayer();
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMin;

CombatBlackboardKey<BSTTuple<TESObjectREFR *, AITimeStamp> > LastFleeDoorKey("LastFleeDoor");
CombatBlackboardFlag HidingBlackboardFlag("Hiding", 1);

CombatBehaviorTreeFlee::CombatBehaviorTreeFlee() : CombatBehaviorTree("Flee") {}

void CombatBehaviorTreeFlee::Initialize() {
    CreateTree(
        AddNode("Flee Context", CreateContext<CombatBehaviorContextFlee>())[
            AddNode("Panic Sequence", CreateObject<CombatBehaviorSequence>())[
                AddRandomSequenceNode("Panic",
                    CreateExpression(GetGameSettingValue<float>, &fCombatFleePanicChance),
                    CreateObject<CombatBehaviorPanic>()),
                AddNode("Flee Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Flee Sequence", CreateObject<CombatBehaviorSequence>())[
                        AddNode("Start Flee",
                            EvaluateFunction(CreateExpression<CombatBehaviorContextFlee>(&CombatBehaviorContextFlee::StartFlee))),
                        AddConditionalSequenceNode("Flee Selector",
                            CreateExpression<CombatBehaviorContextFlee>(&CombatBehaviorContextFlee::CheckShouldFlee),
                            CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                            AddNode("Flee To Ally", CreateObject<CombatBehaviorFleeToAlly>()),
                            AddNode("Flee Through Door", CreateObject<CombatBehaviorFleeThroughDoor>()),
                            AddNode("Flee To Cover", CreateObject<CombatBehaviorFleeToCover>()),
                            AddNode("Flee", CreateObject<CombatBehaviorFlee>()),
                            AddNode("Unrestricted Flee", CreateObject<CombatBehaviorFlee>(1.0f)),
                            AddNode("Boost Confidence", EvaluateFunction(!CreateExpression<CombatState>(&CombatState::BoostConfidence)))
                        ],
                        AddNode("Hide Parallel", CreateObject<CombatBehaviorParallel>())[
                            AddNode("Track Target", CreateObject<CombatBehaviorTrackTarget>()),
                            AddNode("Turn Around", CreateObject<CombatBehaviorFaceAngle>(DEG_180, true)),
                            AddNode("Hide Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                                AddNode("Hide", CreateObject<CombatBehaviorHide>()),
                                AddNode("Boost Confidence", EvaluateFunction(CreateExpression<CombatState>(&CombatState::BoostConfidence)))
                            ]
                        ]
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeFlee FleeTree;

void CombatBehaviorContextFlee::Enter() {
    CombatController *pCombatController = CombatBehaviorController::QCurrentThread()->QController()->QCombatController();
    pCombatController->GetCombatState()->SetFleeing(true);
    pCombatController->ForceUpdateCombatArea();
    pCombatController->QCombatInventory()->ForceEquipmentUpdate();
}

void CombatBehaviorContextFlee::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->SetFleeing(false);
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

bool CombatBehaviorContextFlee::StartFlee() const {
    CombatDialogueManager::QInstance().StartDialogue(CombatBehaviorController::QCurrentThread()->QController()->QCombatController(), 3, 29,
        true, -1.0f);
    return true;
}

void CombatBehaviorContextFlee::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
}

void CombatBehaviorContextFlee::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
}

void CombatBehaviorFleeBase::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorFleeBase::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatAimController *>(pLoad2);
}

#ifdef BETAVERSION
void CombatBehaviorFleeBase::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorFleeToCover::Exit() {
    if (spPath && CombatBehaviorController::QCurrentThread()->QStatus() == CombatBehaviorThread::FAILED)
        spPath->Fail();
}

void CombatBehaviorFleeToCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spCoverLocation);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spCoverSearch);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spCoverSearchResult);
}

void CombatBehaviorFleeToCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorFleeBase::LoadGame(apLoadGameBuffer);
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spCoverLocation = static_cast<CombatCoverLocation *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spCoverSearch = static_cast<CombatCoverSearch *>(pLoad2);
    CombatObject *pLoad3 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spCoverSearchResult = static_cast<CombatCoverSearchResult *>(pLoad3);
}

#ifdef BETAVERSION
void CombatBehaviorFleeToCover::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
    if (spCoverLocation) {
        arDebugText.Print("  ");
        spCoverLocation->DisplayDebugText(arDebugText);
    }
}
#endif

CombatPathingGoalPolicyFlee::CombatPathingGoalPolicyFlee(const NiPoint3 &arLocation, float afMinDistance) : CombatPathingGoalPolicyRetreat(arLocation, afMinDistance) {}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestFlee;

void CombatBehaviorFlee::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    apSaveGameBuffer->SaveData(&fAvoidNodeCost, 4, 0);
}

void CombatBehaviorFlee::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorFleeBase::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fAvoidNodeCost, 4, 4);
}

void CombatBehaviorContextHide::Enter() {
    fUnreachableTargetDistance =
        CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->GetUnreachableTargetDistance(0);
}

void CombatBehaviorContextHide::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    const_cast<CombatBehaviorContextHide *>(this)->CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    UnreachableTargetWorldLoc.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fUnreachableTargetDistance, 4, 0);
}

void CombatBehaviorContextHide::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 8) {
        UnreachableTargetWorldLoc.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fUnreachableTargetDistance, 4, 4);
    }
}

void CombatBehaviorHide::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

void CombatBehaviorHide::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    HideTimer.SaveGame(apSaveGameBuffer);
    CheckHideTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorHide::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    HideTimer.LoadGame(apLoadGameBuffer);
    CheckHideTimer.LoadGame(apLoadGameBuffer);
}

CombatBehaviorTreeHide::CombatBehaviorTreeHide() : CombatBehaviorTree("Hide") {}

void CombatBehaviorTreeHide::Initialize() {
    CreateTree(
        AddNode("Hide Context", CreateContext<CombatBehaviorContextHide>())[
            AddNode("Enable Hiding Flag", CreateObject<CombatBehaviorEnableBlackboardFlag>(&HidingBlackboardFlag))[
                AddNode("Hide Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Hide Sequence", CreateObject<CombatBehaviorSequence>())[
                        AddNode("Hide Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                            AddNode("Hide Behind Cover", CreateObject<CombatBehaviorFleeToCover>()),
                            AddConditionalSelectorNode("Hide Near Player",
                                CreateExpression<Actor>(&Actor::IsPlayerTeammate),
                                CreateObject<CombatBehaviorMoveToReference>(CreateExpression(GetPlayer),
                                    -fCombatHidePlayerTeammateDistanceMin.Float())),
                            AddNode("Find Hiding Place", CreateObject<CombatBehaviorFlee>()),
                            AddNode("Force Success", CreateObject<CombatBehaviorForceSuccess>())
                        ],
                        AddNode("Hide Parallel", CreateObject<CombatBehaviorParallel>())[
                            AddNode("Track Target", CreateObject<CombatBehaviorTrackTarget>()),
                            AddNode("Turn Around", CreateObject<CombatBehaviorFaceAngle>(DEG_180, true)),
                            AddNode("Hide", CreateObject<CombatBehaviorHide>())
                        ]
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeHide HideTree;
