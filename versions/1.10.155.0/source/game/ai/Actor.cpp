#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actor.local.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/movement/actormover.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesanimgroupdef.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern MEM_CONTEXT etMemContextS;
extern SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC;

SettingT<INISettingCollection> bActorSelfShadowing("bActorSelfShadowing:Display", false);
SettingT<INISettingCollection> bDialogueDelayMenuExit("bDialogueDelayMenuExit:Dialogue", true);
SettingT<INISettingCollection> bUseCustomCCShapes("bUseCustomCCShapes:Havok", true);
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);

SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding",
    0.05f);

SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);
SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", true);
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
SettingT<INISettingCollection> bForceJumpingFromGraph("bForceJumpingFromGraph:HAVOK", false);
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
SettingT<INISettingCollection> bVATSSmartCameraCheckDebug("bVATSSmartCameraCheckDebug:VATS", false);
SettingT<INISettingCollection> bDismemberOneLimb("bDismemberOneLimb:Combat", true);
SettingT<INISettingCollection> bDismemberRedressLimb("bDismemberRedressLimb:GamePlay", false);
SettingT<INISettingCollection> bTrackAllDeaths("bTrackAllDeaths:General", false);
SettingT<INISettingCollection> iShowHitVector("iShowHitVector:Combat", 0);
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
SettingT<INISettingCollection> iMaxHiPerfCombatCount("iMaxHiPerfCombatCount:Combat", 4);
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
SettingT<INISettingCollection> iDetectionPicks("iDetectionPicks:GamePlay", 21);
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);
SettingT<INISettingCollection> iDetectionHighNumPicks("iDetectionHighNumPicks", 40);
SettingT<INISettingCollection> bPlayStaggers("bPlayStaggers:Combat", true);
SettingT<INISettingCollection> bPlayHitLocationIdles("bPlayHitLocationIdles:Combat", true);
SettingT<INISettingCollection> bDisableNPCAttacks("bDisableNPCAttacks:Combat", false);
SettingT<INISettingCollection> bDisableAllGore("bDisableAllGore:General", false);
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);
SettingT<INISettingCollection> bUseHitLocationAnim("bUseHitLocationAnim:Combat", true);
SettingT<INISettingCollection> bUseMovementBlockedPackage("bUseMovementBlockedPackage:General", false);
SettingT<INISettingCollection> bUseVelocityObstaclesSC("bUseVelocityObstacles:Pathfinding", true);
SettingT<INISettingCollection> bUseScreenSpaceControlsSC("bUseScreenSpaceMovement:Controls", true);
SettingT<INISettingCollection> bDisableHeadTracking("bDisableHeadTracking:HeadTracking", false);
SettingT<INISettingCollection> iUpdateActorsPerFrame("iUpdateActorsPerFrame:HeadTracking", 10);
SettingT<INISettingCollection> fUpdateDelaySecondsMin("fUpdateDelaySecondsMin:HeadTracking", 1.0f);
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);
SettingT<INISettingCollection> uiAnimationVariableCacheSizeS("uVariableCacheSize:Animation", 64u);

namespace {

SettingT<INISettingCollection> bAnimInterpEnableS("bAnimInterpEnable:Animation", true);
SettingT<INISettingCollection> bFeedbackToGraphFromCharacterControllerS("bFeedbackToGraphFromCharacterController:Animation", true);
SettingT<INISettingCollection> bHumanoidFootIKEnableS("bHumanoidFootIKEnable:Animation", true);
SettingT<INISettingCollection> bAllowGraphDrivenS("bAllowGraphDriven:Animation", true);

}  // namespace

SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);
SettingT<INISettingCollection> uAwakeSoundTransitionTimeMS("uAwakeSoundTransitionTimeMS:Audio", 500u);
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);

SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation",
    0.06666667f);

namespace {

SettingT<INISettingCollection> iMinBonesToGenerateWhileSittingS("iMinBonesToGenerateWhileSitting:Animation", 5);
SettingT<INISettingCollection> iMinBonesForForceMinimalBoneUpdateS("iMinBonesForForceMinimalBoneUpdate:Animation", 3);
SettingT<INISettingCollection> bAssertOnBadMovementAngleFromGraph("bAssertOnBadMovementAngle:Animation", false);
SettingT<INISettingCollection> bUseAnimationBoneLOD("bUseAnimationBoneLOD:Animation", true);
SettingT<INISettingCollection> fFollowerTeleportOffsetFudgeSC("fFollowerTeleportOffsetFudge:Pathfinding", 30.0f);

bool AliasAddPackagesToListFunc::QFoundAlias() {
    return bFoundAlias;
}

}  // namespace

char Actor::GetLastTurn() {
    if (pCurrentProcess)
        return pCurrentProcess->GetLastTurn();
    return 0;
}

void Actor::SetLastTurn(char acVal) {
    if (pCurrentProcess)
        pCurrentProcess->SetLastTurn(acVal);
}

namespace {

DeathItemAdder::DeathItemAdder(Actor &arActor) : rActor(arActor), bAdded(false) {}

bool DeathItemAdder::QAdded() const {
    return bAdded;
}

}  // namespace

int Actor::GetCurrentPackageProcedure() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcedureIndexRunning();
    return 0;
}

namespace {

QualifyAsCurrentPackage::QualifyAsCurrentPackage(Actor *apActor) : pActor(apActor), pResult(0) {}

}  // namespace

bool Actor::GetLocationCleared() const {
    if (pEditorLocation)
        return pEditorLocation->QLocationCleared();
    return false;
}

void Actor::SyncAIProcessToInventory() {}

void Actor::ClearMoveModeAll() {
    StopMoving(1.0f);
}

namespace {

RemoveSinksVisitor::RemoveSinksVisitor(Actor &arActor) : rActor(arActor) {}

}  // namespace

bool Actor::IsCurrentPackage(TESPackage *apPack) {
    return (apPack == pCurrentProcess->GetActorPackage().GetTESPackage()) ? true : false;
}

UnequipObjectFunctor::UnequipObjectFunctor(Actor *apActor) : pActor(apActor) {}

GetBestFoodItemFunctor::GetBestFoodItemFunctor() : pObj(0) {}

TESBoundObject *GetBestFoodItemFunctor::QObj() const {
    return pObj;
}

HasObjectsFunctor::HasObjectsFunctor(TESBoundObject *apObj, PACKAGE_OBJECT_TYPE aeObjectType, int aiNumber, AIProcess *apProcess,
                                     PACKAGE_OBJECT_TYPE aeMatchID) : pObj(apObj), eObjectType(aeObjectType), iNumber(aiNumber),
                                     pProcess(apProcess), eMatchID(aeMatchID), iAmount(0) {}

bool HasObjectsFunctor::QHasObjects() const {
    return iAmount >= iNumber;
}

PACKAGE_OBJECT_TYPE HasObjectsFunctor::QMatchID() const {
    return eMatchID;
}

PutItemInReferenceFunctor::PutItemInReferenceFunctor(TESObjectREFR &arSourceRef, TESObjectREFR *apTargetRef, TESBoundObject *apObj,
                                                     int aiNumber) : rSourceRef(arSourceRef), pTargetRef(apTargetRef), pObj(apObj),
                                                     iNumber(aiNumber) {}

bool Actor::ShouldSteal(TESObjectREFR *apRef, TESBoundObject *apObj) {
    return false;
}

bool Actor::ShouldExamine(TESObjectREFR *apRef) {
    return false;
}

ANIM_GROUP_ENUM Actor::Dodge(unsigned char acMoveDir) {
    return ANIM_GROUP_NONE;
}

CalcEquippedWeightFunctor::CalcEquippedWeightFunctor(Actor *apOwner) : pOwner(apOwner), fTotal(0.0f) {}

FindObjRefIDFunctor::FindObjRefIDFunctor(TESBoundObject *apObject, unsigned int aiID) : pObject(apObject), iID(aiID), bFound(false) {}

bool FindObjRefIDFunctor::QFound() const {
    return bFound;
}

float Actor::GetMaxHeadTrackDistanceFromPC() const {
    if (pRace->QRaceSize() == RACE_SIZE_EXTRA_LARGE)
        return fAIMaxLargeCreatureHeadTrackDistance.Float();
    return fAIMaxHeadTrackDistanceFromPC.Float();
}

namespace NavMeshMovement {

SettingT<INISettingCollection> bUseNavMeshForMovement("bUseNavMeshForMovement:Actor", true);
SettingT<INISettingCollection> fNotVisibleNavmeshMoveDist("fNotVisibleNavmeshMoveDist:Actor", 2048.0f);
SettingT<INISettingCollection> fVisibleNavmeshMoveDist("fVisibleNavmeshMoveDist:Actor", 4096.0f);

}  // namespace NavMeshMovement

SaveLoadMagicCasterVisitor::SaveLoadMagicCasterVisitor(Actor *apCastersOwner) : pCastersOwner(apCastersOwner), ucActiveCasters(0) {}

unsigned char SaveLoadMagicCasterVisitor::QActiveCasters() const {
    return ucActiveCasters;
}

void SaveGameMagicCasterVisitor::TriggerSaveMode() {
    bTrackMode = false;
}

FinishLoadGameMagicCasterVisitor::FinishLoadGameMagicCasterVisitor(BGSLoadFormBuffer *apLoadGameBuffer) :
                                                                   pLoadGameBuffer(apLoadGameBuffer) {}

bool Actor::SetPathfindingGoal(BSPathingLocation &aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    BSPathingCell *pCell = &*aGoalLocation.GetCell();
    TESWorldSpace *pWorldSpace = static_cast<PathingCell *>(pCell)->GetWorldSpace();
    TESObjectCELL *pCell2 = static_cast<PathingCell *>(pCell)->GetCell();
    bool bSetGoal = GetCurrentActorMover()->SetGoal(aGoalLocation.GetLocation(), pCell2, pWorldSpace, afTargetRadius, apAvoidNodes);
    return bSetGoal;
}

ClearActorCachedFightReactionFunctor::ClearActorCachedFightReactionFunctor(Actor *apActor) : pActor(apActor) {}

FindHorsetoRideFunctor::FindHorsetoRideFunctor(Actor *apActor) : pActor(apActor), pHorse(0), bSteal(false) {}

namespace {

ProcessDamageImpactsVisitor::ProcessDamageImpactsVisitor(Actor *apActor) : pActor(apActor) {}

}  // namespace

FindNPCActorInFactionFunctor::FindNPCActorInFactionFunctor(TESFaction *apFaction) : pNPC(0), pActor(0), pFaction(apFaction) {}

int Actor::GetLastDayProcessed() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcessedDay();
    return -1;
}

int Actor::GetLastMonthProcessed() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcessedMonth();
    return -1;
}

int Actor::GetLastYearProcessed() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcessedYear();
    return -1;
}

float Actor::GetLastDateProcessed() {
    if (pCurrentProcess)
        return static_cast<float>(pCurrentProcess->GetLastDateProcessed());
    return -1.0f;
}

unsigned int Actor::GetChangeFlagsForPackage(TESPackage *apPackage) {
    return 0;
}

namespace {

OnWarpToMultipleAdapter::OnWarpToMultipleAdapter(Actor &arActor) : rActor(arActor) {}

BSContainer::ForEachResult OnWarpToMultipleAdapter::operator()(const MovementMessageWarpToLocation &arMessage) {
    return rActor.OnWarpActor(arMessage);
}

}  // namespace

void Actor::FreezeGraphLocomotionEvents(bool abFreeze) {
    if (pCurrentProcess)
        pCurrentProcess->FreezeGraphLocomotionEvents(abFreeze);
}

namespace {

SettingT<INISettingCollection> fDecapInitialSpeed("fDecapInitialSpeed:Combat", 250.0f);

}  // namespace

void Actor::ClearPerks() {
    if (pCurrentProcess)
        pCurrentProcess->ClearPerks();
}

namespace {

GetClothingValueVisitor::GetClothingValueVisitor(float afArmorScale, float afArmorBase) : fTotal(0.0f), fArmorScale(afArmorScale),
                                                 fArmorBase(afArmorBase) {}

}  // namespace

BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *Actor::GetBoneScaleMap(bool abRecreate, NiAVObject *apAlternate3D) {
    if (pCurrentProcess)
        return pCurrentProcess->GetBoneScaleMap(*this, abRecreate, apAlternate3D);
    return 0;
}

SettingT<INISettingCollection> fFXPickMaxDistance("fFXPickMaxDistance:Display", 1000.0f);
