#include <float.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bseventflags.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementformidmanager.h"
#include "game/ai/actor.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/processlists.h"
#include "game/ai/processlists.local.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ActorRelativeToPlayer { extern unsigned int uiFront; }
namespace ActorRelativeToPlayer { extern unsigned int uiCount[2]; }
namespace ActorRelativeToPlayer { extern Entry ActorsA[2][64]; }

SettingT<INISettingCollection> iLowProcessingMilliseconds("iLowProcessingMilliseconds:General", 2);
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);
SettingT<INISettingCollection> bConstantlySwitchClothLOD("bConstantlySwitchClothLOD:Cloth", false);
SettingT<INISettingCollection> bAnimateClothOnSitSleep("bAnimateClothOnSitSleep:Cloth", true);
SettingT<INISettingCollection> bAnimateClothOnSwim("bAnimateClothOnSwim:Cloth", true);
SettingT<INISettingCollection> bAnimateClothOnDown("bAnimateClothOnDown:Cloth", true);
SettingT<INISettingCollection> bAnimateClothOnDead("bAnimateClothOnDead:Cloth", false);
SettingT<INISettingCollection> bSimulateClothDisable("bSimulateClothDisable:Cloth", false);
SettingT<INISettingCollection> bParallelAnimUpdateS("bParallelAnimUpdate:General", false);
SettingT<INISettingCollection> bTaskletActorSceneGraphUpdates("bTaskletActorSceneGraphUpdates:General", true);
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);

namespace {

PushMatchingEffectsFunctor::PushMatchingEffectsFunctor(BSTempEffect *apEffect) : pEffect(apEffect) {}

BSContainer::ForEachResult PushMatchingEffectsFunctor::operator()(BSTempEffect *apEffect) {
    if (apEffect && apEffect->GetStackable() && apEffect->GetStackableMatch(pEffect))
        apEffect->Push();
    return BSContainer::Continue;
}

PopMatchingEffectsFunctor::PopMatchingEffectsFunctor(BSTempEffect *apEffect) : pEffect(apEffect) {}

BSContainer::ForEachResult PopMatchingEffectsFunctor::operator()(BSTempEffect *apEffect) {
    if (apEffect && apEffect->GetStackable() && apEffect->GetStackableMatch(pEffect))
        apEffect->Pop();
    return BSContainer::Continue;
}

RemoveMatchingCellFunctor::RemoveMatchingCellFunctor(const TESObjectCELL *apCell) : pCell(apCell) {}

bool RemoveMatchingCellFunctor::operator()(BSTempEffect *apEffect) const {
    if (apEffect) {
        if (apEffect->GetCell() == pCell) {
            apEffect->SetCell(0);
            return apEffect->GetClearWhenCellIsUnloaded();
        }
        return false;
    }
    return true;
}

UpdateAndRemoveFunctor::UpdateAndRemoveFunctor(float afDelta) : fDeltaTime(afDelta) {}

FindTempEffectFunctor::FindTempEffectFunctor(unsigned int auiEffectID) : uiEffectID(auiEffectID),
                                             hActor(BSUntypedPointerHandle<21, 5>::hNull), pArtObj(0), pResult(0) {}

FindTempEffectFunctor::FindTempEffectFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor,
                                             BGSArtObject *apArtObj) : uiEffectID(0), hActor(ahActor), pArtObj(apArtObj), pResult(0) {}

void FindTempEffectFunctor::Reset() {
    pResult = 0;
}

BSTempEffect *FindTempEffectFunctor::QResult() {
    return pResult;
}

SuspendReferenceTempEffectFunctor::SuspendReferenceTempEffectFunctor(BSPointerHandle<TESObjectREFR,
                                                                     BSUntypedPointerHandle<21, 5> > ahReference) :
                                                                     hReference(ahReference) {}

DetachTempEffectFunctor::DetachTempEffectFunctor(bool abImmediate) : bImmediate(abImmediate) {}

BSContainer::ForEachResult DetachTempEffectFunctor::operator()(BSTempEffect *apEffect) const {
    if (apEffect) {
        if (bImmediate)
            apEffect->Detach();
        else
            TaskQueueInterface::GetInstance()->QueueDetachTempEffect(apEffect);
    }
    return BSContainer::Continue;
}

}  // namespace

namespace ActorRelativeToPlayer {

void Entry::Set(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle, float afDist) {
    hHandle = ahHandle;
    fDistance = afDist;
}

BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Entry::QHandle() const {
    return BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(hHandle);
}

bool Entry::operator<(float afDist) const {
    return afDist > fDistance;
}

bool Entry::operator>(float afDist) const {
    return afDist < fDistance;
}

bool Entry::operator==(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle) const {
    return hHandle == ahHandle;
}

unsigned int QFront() {
    return uiFront;
}

unsigned int QBack() {
    return 1 - uiFront;
}

Entry *QFrontBuffer() {
    return &ActorsA[uiFront][0];
}

Entry *QBackBuffer() {
    return &ActorsA[1 - uiFront][0];
}

unsigned int QFrontCount() {
    return uiCount[uiFront];
}

unsigned int QBackCount() {
    return uiCount[1 - uiFront];
}

void IncBackCount() {
    ++uiCount[1 - uiFront];
}

void Start() {
    uiCount[1 - uiFront] = 0;
}

}  // namespace ActorRelativeToPlayer

void LowListIndex::SetReady() {
    StartEvent.Signal();
}

float LowListIndex::QHour() {
    return Hour;
}

float LowListIndex::QDelta() {
    return Delta;
}

bool LowListIndex::QSleeping() {
    return bSleeping;
}

void ProcessLists::ResetLowListUpdateHelper() {
    LowListIndex::Reset();
}

namespace ProcessListJobs {

ActorProcessData::ActorProcessData() {
    spActor = 0;
    fDelta = 0.0f;
    bRunMovement = false;
}

void ActorProcessData::SGUpdate() {
    ProcessLists::UpdateActorAnimScenegraph(spActor);
}

MFJobData::MFJobData(MuzzleFlash *apFlash, float afDeltaTime, bool abRemoved) : pFlash(apFlash), fDeltaTime(afDeltaTime),
                     bRemoved(abRemoved) {}

}  // namespace ProcessListJobs

namespace {

SettingT<INISettingCollection> fClothLODDistanceSqr("fClothLODDistanceSqr:Cloth", 5000000.0f);
SettingT<INISettingCollection> fClothTimingBudget("fClothTimingBudget:Cloth", 0.01f);
SettingT<INISettingCollection> uMaxSimulatedClothCount("uMaxClothCount:Cloth", 100u);
SettingT<INISettingCollection> uMaxAnimatedClothCount("uMaxClothCount:Cloth", 200u);

bool ChangeProcessLevelFunctor::QStartOver() const {
    return bStartOver;
}

CountSavedTempEffectsVisitor::CountSavedTempEffectsVisitor() : uiCount(0) {}

unsigned int CountSavedTempEffectsVisitor::QCount() const {
    return uiCount;
}

BSContainer::ForEachResult CountSavedTempEffectsVisitor::operator()(NiPointer<BSTempEffect> &arItem) {
    if (arItem->GetManagerHandlesSaveLoad())
        ++uiCount;
    return BSContainer::Continue;
}

SaveTempEffectVisitor::SaveTempEffectVisitor(BGSSaveGameBuffer *apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}

FinishLoadTempEffectVisitor::FinishLoadTempEffectVisitor(BGSLoadGameBuffer *apLoadGameBuffer) : pLoadGameBuffer(apLoadGameBuffer) {}

BSContainer::ForEachResult FinishLoadTempEffectVisitor::operator()(NiPointer<BSTempEffect> &arItem) {
    if (arItem->GetManagerHandlesSaveLoad())
        arItem->FinishLoadGame(pLoadGameBuffer);
    return BSContainer::Continue;
}

}  // namespace

void ProcessLists::ResetPlayerActionsCommentTimer() {
    fPlayerActionCommentTimer -= 0.5f;
}

void ProcessListMovementInterface::ForOneMovementController(unsigned int aID, IMovementControllerFunctor &arFunctor) const {
    ProcessLists::QInstance().ForOneMovementController(aID, arFunctor);
}

namespace {

GetClosestActorPtrFunctor::GetClosestActorPtrFunctor(NiPointer<Actor> &arOutPtr) : rOutPtr(arOutPtr), fClosestActorDistSqr(FLT_MAX) {}

void GetClosestActorPtrFunctor::operator()(const NiPointer<Actor> &aspActor, float afSqrDist) {
    if (afSqrDist < fClosestActorDistSqr) {
        fClosestActorDistSqr = afSqrDist;
        rOutPtr = aspActor;
    }
}

MovementControllerAIAdapter::MovementControllerAIAdapter(IMovementControllerFunctor &arFunctor) : rFunctor(arFunctor) {}

BSContainer::ForEachResult MovementControllerAIAdapter::operator()(MovementControllerNPC &arController) {
    return rFunctor(arController);
}

}  // namespace
