#include <float.h>
#include <windows.h>
#include "bsaudio/bsaudioenums.h"
#include "bscore/bscoretypes.h"
#include "bscore/bseventflags.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementformidmanager.h"
#include "game/ai/actor.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/processlists.local.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/packagedefs.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

static float fSystemTimeClock = 0.0f;
namespace { extern BSTArray<PackageLocationsAwaitingPaths> PackageLocationsAwaitingPathsA; }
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

IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor() {
}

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

BSSpinLock TempChangeListLock;
BSSpinLock ProcessArraysLock;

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

ActorRelativeToPlayer::Entry ActorsA[2][64];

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

LowListIndex::~LowListIndex() {
    End();
}

void LowListIndex::WaitReady() {
    StartEvent.Wait();
}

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

void LowListIndex::Start() {
    ++Active;
}

void LowListIndex::End() {
    --Active;
    EndEvent.Signal();
}

bool LowListIndex::CheckTime(bool abCheckTime) {
    if (abCheckTime)
        bTimeout = Timer.Check();
    return bTimeout;
}

void ProcessLists::ResetLowListUpdateHelper() {
    LowListIndex::Reset();
}

BSEventNotifyControl ProcessLists::ProcessEvent(const PositionPlayerEvent &arEvent, BSTEventSource<PositionPlayerEvent> *) {
    if (arEvent.QType() == PositionPlayerEvent::FINISH_POSITION_PLAYER)
        RemoveStaleHandles();
    return Continue;
}

namespace ProcessListJobs {

ActorProcessData::ActorProcessData() : fDelta(0.0f), bRunMovement(false) {}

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

}  // namespace

void ProcessLists::SetSystemTimeClock(float afvalue) {
    fSystemTimeClock = afvalue;
    if (100000.0 < afvalue)
        fSystemTimeClock = 0.0f;
    int i = _isnan(fSystemTimeClock);
    if (!i && (i = _finite(fSystemTimeClock), i ? true : false))
        return;
    fSystemTimeClock = 0.0f;
}

void ProcessLists::EnableAI(bool abEnable) {
    bRunSchedules = abEnable;
    if (abEnable)
        return;
    TurnOffMovementinHigh();
}

void ProcessLists::ToggleAI() {
    bRunSchedules = !bRunSchedules;
    if (!bRunSchedules)
        TurnOffMovementinHigh();
}

void ProcessLists::ToggleMovement() {
    bRunMovement = !bRunMovement;
}

void ProcessLists::ToggleAnimation() {
    bRunAnimations = !bRunAnimations;
}

namespace {

bool ChangeProcessLevelFunctor::QStartOver() const {
    return bStartOver;
}

}  // namespace

BSSimpleList<BSPointerHandle<Actor> > *ProcessLists::GetAliveActorList() {
    return &AliveActorList;
}

void ProcessLists::RemoveIdleChatterActorList(BSPointerHandle<Actor> ahActor) {
    IdleChatterActorList.Remove(ahActor, 0, 0);
}

bool ProcessLists::IsInIdleChatterActorList(BSPointerHandle<Actor> ahActor) {
    BSSimpleList<BSPointerHandle<Actor> > *pkFirst = &IdleChatterActorList;
    while (pkFirst && pkFirst->GetItem() != ahActor)
        pkFirst = pkFirst->GetNext();
    return pkFirst != 0;
}

void ProcessLists::RemoveRandomDialogueActorList(BSPointerHandle<Actor> ahActor) {
    RandomDialogueActorList.Remove(ahActor, 0, 0);
}

bool ProcessLists::IsInRandomDialogueActorList(BSPointerHandle<Actor> ahActor) {
    BSSimpleList<BSPointerHandle<Actor> > *pkFirst = &RandomDialogueActorList;
    if (pkFirst) {
        while (pkFirst && pkFirst->GetItem() != ahActor)
            pkFirst = pkFirst->GetNext();
    }
    return pkFirst != 0;
}

void ProcessLists::RemoveAliveActor(BSPointerHandle<Actor> ahActor) {
    AliveActorList.Remove(ahActor, 0, 0);
}

bool ProcessLists::InitPackageLocationsStillWaitingP() const {
    return PackageLocationsAwaitingPathsA.QSize() != 0;
}

bool ProcessLists::IsEnemyFactionofOtherCrime(TESFaction *apFaction, Crime *apCrime) {
    bool bflag = false;
    BSSimpleList<Crime *> *plist = GlobalCrimeListArray[3];
    if (plist) {
        for (BSSimpleList<Crime *> *pNode = plist; pNode; pNode = pNode->GetNext()) {
            if (pNode->IsEmpty())
                break;
            if (bflag)
                break;
            Crime *pcrime = pNode->GetItem();
            if (pcrime != apCrime && pcrime->QCrimeFaction() == apFaction)
                bflag = true;
        }
    }
    if (!bflag) {
        plist = GlobalCrimeListArray[4];
        if (plist) {
            for (BSSimpleList<Crime *> *pSimpleList = plist; pSimpleList; pSimpleList = pSimpleList->GetNext()) {
                if (pSimpleList->IsEmpty())
                    break;
                if (bflag)
                    break;
                Crime *pCrime = pSimpleList->GetItem();
                if (pCrime != apCrime && pCrime->QCrimeFaction() == apFaction)
                    bflag = true;
            }
        }
    }
    return bflag;
}

Crime *ProcessLists::GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE aeType, unsigned int aiCrime) {
    if (static_cast<unsigned int>(aeType) <= 7) {
        BSSimpleList<Crime *> *pitem = GlobalCrimeListArray[aeType];
        Crime *preturncrime = 0;
        while (pitem && pitem->GetItem() && !preturncrime) {
            Crime *pcrime = pitem->GetItem();
            pitem = pitem->GetNext();
            if (pcrime && pcrime->GetCrimeNumber() == aiCrime)
                preturncrime = pcrime;
        }
        return preturncrime;
    }
    return 0;
}

void ProcessLists::RemoveCrimeGlobalCrimeList(Crime *apCrime) {
    if (apCrime) {
        PackageNS::CRIME_TYPE type = apCrime->GetCrimeType();
        if (type >= PackageNS::CRIME_TYPE_STEAL && type < static_cast<PackageNS::CRIME_TYPE>(8)) {
            BSSimpleList<Crime *> *pGlobalCrimeList = GlobalCrimeListArray[type];
            if (pGlobalCrimeList)
                pGlobalCrimeList->Remove(*reinterpret_cast<Crime *const *>(&apCrime), 0, 0);
        }
    }
}

unsigned short ProcessLists::GetCrimeIndex(PackageNS::CRIME_TYPE aeType, Crime *apCrime) {
    unsigned short iindex = 0;
    BSSimpleList<Crime *> *plist = GlobalCrimeListArray[aeType];
    for (;;) {
        if (!plist)
            return 0;
        BSSimpleList<Crime *> *next = static_cast<BSSimpleList<Crime *> *>(plist->GetNext());
        if (plist->IsEmpty())
            return 0;
        if (apCrime == plist->GetItem())
            return iindex;
        ++iindex;
        plist = next;
    }
}

Crime *ProcessLists::GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, unsigned short aiCrimeIndex) {
    unsigned short iindex = 0;
    for (BSSimpleList<Crime *> *plist = GlobalCrimeListArray[aeType]; plist; plist = plist->GetNext()) {
        if (plist->IsEmpty())
            return 0;
        if (iindex == aiCrimeIndex)
            return plist->GetItem();
        ++iindex;
    }
    return 0;
}

void ProcessLists::AddTempEffect(BSTempEffect *apTempEffect) {
    TaskQueueInterface::GetInstance()->QueueAddTempEffect(apTempEffect);
}

void ProcessLists::RemoveTempEffect(BSTempEffect *apTempEffect) {
    TaskQueueInterface::GetInstance()->QueueRemoveTempEffect(apTempEffect);
}

void ProcessLists::PrintActorsInDialog() {
}

void ProcessLists::InitLoadGame(BGSLoadGameBuffer *) {
    CalculateAliveActorList();
}

namespace {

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

void ProcessLists::CleanUpHandleListsAndMaps() {
}

void ProcessListMovementInterface::ForOneMovementController(unsigned int aID, IMovementControllerFunctor &arFunctor) const {
    ProcessLists::QInstance().ForOneMovementController(aID, arFunctor);
}

bool ProcessListMovementInterface::IsPlayerWaiting() const {
    return pPlayer->IsSleepingorResting();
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
