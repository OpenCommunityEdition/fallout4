#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bssystem/bstcreatefactory.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorsearch.h"
#include "game/ai/combat/combatbehaviorsearch.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/movement/pathingstreamsaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/pathinglockdata.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatSearchLocationCheckDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic;
extern SettingT<GameSettingCollection> fCombatSearchCheckInterruptInitialTime;
extern SettingT<GameSettingCollection> fCombatSearchInvestigateTime;
extern SettingT<GameSettingCollection> fCombatSearchLookTime;

CombatBehaviorTreeSearch::CombatBehaviorTreeSearch() : CombatBehaviorTree("Search") {}

void CombatBehaviorTreeSearch::Initialize() {
    CreateTree(
        AddNode("Search Context", CreateContext<CombatBehaviorContextSearch>())[
            AddNode("Search Sequence", CreateObject<CombatBehaviorSequence>())[
                AddNode("Search Start Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddConditionalSelectorNode("Wait to Start Search",
                        !CreateExpression<CombatGroup>(&CombatGroup::GetTargetObserved, Target),
                        CreateObject<CombatBehaviorIdle>(CreateExpression(CombatAIFormulas::CalcSearchStartWaitTime, Attacker, Target))),
                    AddConditionalSelectorNode("Take Cover",
                        !CreateExpression<CombatGroup>(&CombatGroup::GetTargetIdentified, Target),
                        CreateObject<CombatBehaviorSearchTakeCover>()),
                    AddNode("Force Success", CreateObject<CombatBehaviorForceSuccess>())
                ],
                AddNode("Search Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Search Parallel", CreateObject<CombatBehaviorParallel>())[
                        AddNode("Search Sequence", CreateObject<CombatBehaviorSequence>())[
                            AddNode("Search Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                                AddNode("Search Location", CreateObject<CombatBehaviorSearchLocation>(CombatSearchLocation::IMPORTANT)),
                                AddNode("Search", CreateObject<CombatBehaviorSearch>(CombatSearchLocation::IMPORTANT)),
                                AddNode("Search Unimportant Location",
                                    CreateObject<CombatBehaviorSearchLocation>(CombatSearchLocation::STANDARD)),
                                AddNode("Search Wander", CreateObject<CombatBehaviorSearchWander>(CombatSearchLocation::STANDARD)),
                                AddNode("Search Center", CreateObject<CombatBehaviorSearchCenter>(CombatSearchLocation::STANDARD)),
                                AddNode("Idle Sequence", CreateObject<CombatBehaviorSequence>())[
                                    AddNode("Search Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f)),
                                    AddNode("Fail Search", CreateObject<CombatBehaviorForceFail>())
                                ]
                            ],
                            AddNode("Investigate Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                                AddConditionalSelectorNode("Investigating From Cover",
                                    CreateExpression<Actor>(&ActorState::IsInCover),
                                    CreateObject<CombatBehaviorSearchInvestigateFromCover>(CreateExpression(GetGameSettingValue<float>, &fCombatSearchInvestigateTime))),
                                AddNode("Investigating Door", CreateObject<CombatBehaviorSearchInvestigateDoor>()),
                                AddConditionalSelectorNode("Investigating",
                                    CreateExpression<CombatBehaviorContextSearch>(&CombatBehaviorContextSearch::QCurrentSearchPriority) > 2,
                                    CreateObject<CombatBehaviorIdle>(CreateExpression(GetGameSettingValue<float>, &fCombatSearchInvestigateTime))),
                                AddNode("Looking",
                                    CreateObject<CombatBehaviorIdle>(CreateExpression(GetGameSettingValue<float>, &fCombatSearchLookTime)))
                            ],
                            AddNode("!Clear Cover Location",
                                ExecuteFunction(CreateExpression<CombatBehaviorContextSearch>(&CombatBehaviorContextSearch::SetCoverLocation, nullptr)))
                        ],
                        AddNode("!Find Search Location",
                            UpdateFunction(!CreateExpression<CombatBehaviorContextSearch>(&CombatBehaviorContextSearch::CheckForNewSearchLocation)))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeSearch SearchTree;

void CombatBehaviorContextSearch::Enter() {
    CheckInterruptTimer.Reset(fCombatSearchCheckInterruptInitialTime.Float());
}

void CombatBehaviorContextSearch::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

void CombatBehaviorContextSearch::SetCoverLocation(CombatCoverLocation *apCoverLocation) {
    spCoverLocation = apCoverLocation;
}

void CombatBehaviorContextSearch::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextSearch>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
    InvestigateLocation.SaveGame(apSaveGameBuffer);
    CheckInterruptTimer.SaveGame(apSaveGameBuffer);
    fCurrentSearchStartTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&uiCurrentSearchPriority, sizeof(uiCurrentSearchPriority), 0);
}

void CombatBehaviorContextSearch::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorContext<CombatBehaviorContextSearch>::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
    InvestigateLocation.LoadGame(apLoadGameBuffer);
    CheckInterruptTimer.LoadGame(apLoadGameBuffer);
    fCurrentSearchStartTimeStamp.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&uiCurrentSearchPriority, sizeof(uiCurrentSearchPriority));
}

bool CombatPathingGoalPolicySearch::GetGoalLocation(NiPoint3 &arLocation) {
    arLocation = GoalLocation;
    return true;
}

void CombatPathingGoalPolicySearch::AddIgnoreLocation(const NiPoint3 &arLocation) {
    IgnoreLocationArray.Add(arLocation);
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestSearch;

void CombatPathingGoalPolicySearch::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    unsigned int saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoreLocationArray.SetSize(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        apLoadGameBuffer->LoadData(const_cast<NiPoint3 *>(&IgnoreLocationArray[arrayLoop]), 12);
    apLoadGameBuffer->LoadData(&SearchLocation, 12);
    GoalLocation = NiPoint3::ZERO;
}

CombatSearchLockData::CombatSearchLockData() {
}

void CombatBehaviorSearch::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CheckTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorSearch::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CheckTimer.LoadGame(apLoadGameBuffer);
}

CombatPathingGoalPolicySearchWander::CombatPathingGoalPolicySearchWander(const BSPointerHandle<Actor> &arhActor, const BSTSmartPointer<BSPathingLOSGridMap> &arspLOSGridMap) : hActor(arhActor), spLOSGridMap(arspLOSGridMap) {}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestSearchWander;

float CombatPathingGoalPolicySearchWander::GetHeuristic(const CombatNavmeshSearchNode &arNode) {
    return (arNode.Location - WanderLocation).Length();
}

void CombatPathingGoalPolicySearchWander::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveData(&WanderLocation, sizeof(WanderLocation), 0);
}

void CombatPathingGoalPolicySearchWander::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadData(&WanderLocation, sizeof(WanderLocation));
}

void CombatBehaviorSearchWander::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorSearchWander::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

CombatPathingGoalPolicyInvestigateLocation::CombatPathingGoalPolicyInvestigateLocation(CombatCoverSearch *apCoverSearch, float afLOSDistance) : CombatPathingGoalPolicyFindCover(apCoverSearch), fLOSDistance(afLOSDistance) {}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> autoRegisterCombatPathingRequestInvestigateLocation;

float CombatPathingGoalPolicyInvestigateLocation::GetGoalHeuristic(const CombatNavmeshSearchNode &arNode) const {
    if (arNode.QUserData() == 0xFFFF)
        return fCombatSearchLocationLOSGoalHeuristic.Float();
    return CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
}

void CombatPathingGoalPolicyInvestigateLocation::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingGoalPolicyFindCover::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fLOSDistance, sizeof(fLOSDistance), 0);
}

void CombatPathingGoalPolicyInvestigateLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fLOSDistance, sizeof(fLOSDistance));
}

bool CombatBehaviorSearchLocation::CheckSearchLocationSeen(Actor *apAttacker) {
    bool bresult = false;
    BGSWorldLocation attackerWorldLoc = apAttacker->GetWorldLocation();
    float fminDistance = fCombatSearchLocationCheckDistance.uValue.f + SearchLocation.QRadius();
    float distance = attackerWorldLoc.GetDistanceSquared(SearchLocation.QLocation());
    if (distance < fminDistance * fminDistance) {
        SearchPathingLocation.ClearTriangleData();
        if (CombatUtilities::CheckNavmeshLineOfSight(SearchPathingLocation, attackerWorldLoc.GetPoint()))
            bresult = true;
    }
    return bresult;
}

void CombatBehaviorSearchLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spCoverSearch);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spCoverSearchResult);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spCoverLocation);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    SearchLocation.SaveGame(apSaveGameBuffer);
    CheckTimer.SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    SearchPathingLocation.Write(stream);
}

void CombatBehaviorSearchCenter::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorSearchCenter::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

void CombatBehaviorSearchInvestigateDoor::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    FadeTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hSearchDoor, 0);
}

void CombatBehaviorSearchInvestigateDoor::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    FadeTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hSearchDoor);
}

void CombatBehaviorSearchInvestigateFromCover::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

void CombatBehaviorSearchInvestigateFromCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorIdle::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorSearchInvestigateFromCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorIdle::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

void CombatBehaviorSearchTakeCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spCoverSearch);
    CombatObject::Save(apSaveGameBuffer, spCoverSearchResult);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorSearchTakeCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spCoverSearch);
    CombatObject::Load(apLoadGameBuffer, spCoverSearchResult);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    WaitTimer.LoadGame(apLoadGameBuffer);
}
