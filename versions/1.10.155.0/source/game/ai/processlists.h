#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssemaphore.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/packagedefs.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Game/AI/ProcessLists.h"

class AIProcess;
class Actor;
class BGSArtObject;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class BSTempEffect;
class Crime;
class MobIterOperator;
class MovementControllerNPC;
class MuzzleFlash;
class NiAVObject;
class NiPoint3;
class PlayerCharacter;
class ProcessLists;
class Projectile;
class SyncQueueObj;
class TESEffectShader;
class TESFaction;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
struct IMovementControllerFunctor;
struct IMovementControllerNPCFunctor;
struct IMovementState;
struct PositionPlayerEvent;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSJobs { class JobList; }

class MobIterOperator {
public:
    virtual ~MobIterOperator() {}
    virtual void Operate(Actor *) = 0;
    MobIterOperator() : eType(static_cast<PROCESS_TYPE>(0)) {}
    void SetProcessType(PROCESS_TYPE aeType) { eType = aeType; }
    PROCESS_TYPE QProcessType() { return eType; }
protected:
    PROCESS_TYPE eType;
};

struct IMovementControllerNPCFunctor {
    virtual ~IMovementControllerNPCFunctor();
    virtual BSContainer::ForEachResult operator()(MovementControllerNPC &) = 0;
};

extern NiPointer<PlayerCharacter> pPlayer;

namespace ActorRelativeToPlayer {
unsigned int GetNActors(BSPointerHandle<Actor> *apContainer, unsigned int auiContainerSize, float afDistance,
                        bool (*apFunc)(BSPointerHandle<Actor>));
}

// The actors by the level of their AI process
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    enum LevelFlags {
        LOW = 1,
        MIDDLELOW,
        MIDDLEHIGH = 4,
        HIGH = 8,
        MIDDLES = 6,
        ALLLOW,
        ALL = 15,
    };
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
        virtual bool IsValid(Actor *) = 0;
    };
    struct ActorAndProcess {
        ActorAndProcess(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > &aspActor,
                        AIProcess *apProcess, float afDelta);
        ActorAndProcess();
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
        AIProcess *pProcess;
        float fDelta;
    };
    typedef BSTArray<NiPointer<BSTempEffect>> TempEffectArray;
    ProcessLists();
    virtual ~ProcessLists();
    void AddReferenceUnique(BSPointerHandle<Actor> ahActor, PROCESS_TYPE aWhichList);
    void AddReference(BSPointerHandle<Actor> ahActor, PROCESS_TYPE aWhichList);
    void RemoveReference(BSPointerHandle<Actor> ahActor, PROCESS_TYPE aWhichList);
    void ChangeProcessLevel(TESObjectCELL *apCell, bool abChangeLevel, bool abForceLastSeenTime);
    void ProcessActorsAnimationPose(TESObjectCELL *apCell);
    bool GetUpdateInPlayerCell() { return bUpdateActorsInPlayerCell; }
    void SetUpdateInPlayerCell(bool abUpdate) { bUpdateActorsInPlayerCell = abUpdate; }
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    void ChangeProcessLevelTempList();
    void UpdateFollowerTempList();
    void UpdateProcessLists();
    void RemoveStaleHandles();
    void LowMovementMessages();
    void QueueLowMovementMessage(Actor &arActor);
    void ResetPlayerActionsCommentTimer();
    void SetPlayerActionsCommentTimer(float afTime) { fPlayerActionCommentTimer = afTime; }
    float QPlayerActionsCommentTimer() const { return fPlayerActionCommentTimer; }
    void UpdateNonHighActors(float afSecondsPassed, bool abSleeping, ProcessLists::LevelFlags aeFlags);
    static void ResetLowListUpdateHelper();
    void UpdateLowList();
    void UpdateLowListHelp();
    void UpdateMiddleLowList(bool abCheckTime);
    void UpdateMiddleHighList(bool abCheckTime);
    void UpdateActorsMovementImmediate(float afDelta) const;
    void UpdateActorsMovementPlayerSleepWait(float afDelta) const;
    void Update3DAfterResting();
    void SkipHighListFadeIn();
    void UpdateLowProcessStaticGameTimeValues();
    void InitPackageLocations();
    void DisableExcessDeadActors(float afDeltaTime);
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
    bool InitPackageLocationsStillWaitingP() const;
    void RebuildActorsCloseToPlayer();
    BSSimpleList<BSPointerHandle<Actor> > *GetAliveActorList();
    void InsertAliveActor(BSPointerHandle<Actor> ahActor);
    void RemoveAliveActor(BSPointerHandle<Actor> ahActor);
    void CalculateAliveActorList();
    void PopIdleChatterActorList();
    void InsertIdleChatterActorList(BSPointerHandle<Actor> ahActor);
    void RemoveIdleChatterActorList(BSPointerHandle<Actor> ahActor);
    bool IsIdleChatterActorListEmpty() const;
    bool IsInIdleChatterActorList(BSPointerHandle<Actor> ahActor);
    void PopRandomDialogueActorList();
    void InsertRandomDialogueActorList(BSPointerHandle<Actor> ahActor);
    void RemoveRandomDialogueActorList(BSPointerHandle<Actor> ahActor);
    bool IsRandomDialogueActorListEmpty() const;
    bool IsInRandomDialogueActorList(BSPointerHandle<Actor> ahActor);
    void GetActorTargetinganObject(unsigned int aId, TESObjectREFR *apTarget, BSScrapArray<BSPointerHandle<Actor> > &arOutArray);
    bool IsActorTargetingREFinPackage(const TESObjectREFR *apActor, PTYPE apType, bool bOnlyHigh);
    void NullOutActorsPackage(TESPackage *apPackage);
    void IterateMobs(MobIterOperator &arIterOp);
    void EnableAI(bool abEnable);
    void ToggleAI();
    void ToggleMovement();
    void ToggleAnimation();
    bool QRunSchedules() const { return bRunSchedules; }
    bool QRunMovement() const { return bRunMovement; }
    bool QRunAnimations() const { return bRunAnimations; }
    void UpdateHighListTargets();
    void NullOutTargetRef(TESObjectREFR *apRef, bool abDeleted);
    void NullOutActorInCrimeList(TESObjectREFR *apRef);
    BSPointerHandle<Actor> GetActorRefInHigh(TESFaction *apFaction, bool abDetection, bool abClosetoPlayer);
    BSPointerHandle<Actor> GetActorRefInHigh(TESNPC *, bool);
    BSPointerHandle<Actor> GetOwnerIfStealingIsCrime(TESFaction *apFaction, TESNPC *apNpc, Crime *apCrime, bool abPlayerCriminal);
    void ReferDestructorNullOut(TESObjectREFR *apActor);
    float GetSystemTimeClock();
    void SetSystemTimeClock(float afvalue);
    void TurnOffMovementinHigh();
    int GetNumberOfActorsInHigh() { return iNumberHighActors; }
    int GetNumberOfFullyEnabledActorsInHigh() { return iNumberFullyEnabledHighActors; }
    void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm);
    void StopCombatandAlarmonPlayerTeammates();
    bool GetAlarmRunningOnPlayer() const;
    void AddActorToTempChangeList(Actor *apActor);
    void RemoveActorFromTempChangeList(Actor *apActor);
    void LockTempChangeList(BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> &arLock);
    void MoveActorsToJailMarker(TESObjectREFR *apDoor, TESObjectREFR *apMarkercheck, bool abSetWaiting);
    void MoveActorsToReference(TESObjectREFR *apMarker, bool abCommandedUseHorseMarker, TESObjectREFR *apHorseMarker);
    void MoveFollowersOnToPlayer();
    void UpdateFollowersPackages();
    void AddtoGlobalCrimeList(Crime *apCrime);
    BSSimpleList<Crime *> *RemoveCrimesForYieldCheck(float afTime);
    bool IsCrimeinGlobalCrimeList(Actor *, Actor *, Actor *, PackageNS::CRIME_TYPE, TESForm *, unsigned int);
    bool IsCrimeinGlobalCrimeList(Crime *apCrime);
    void RemoveCrimeGlobalCrimeList(Crime *apCrime);
    void RemoveAllCrimesforAnActor(Actor *apActor);
    bool IsEnemyFactionofOtherCrime(TESFaction *apFaction, Crime *apCrime);
    int GetNumberofCrimes(PackageNS::CRIME_TYPE aeType, Actor *apActor);
    Crime *GetCrimeinGlobalCrimeList(Actor *apCriminal, TESObjectREFR *apVictim, PackageNS::CRIME_TYPE aeType);
    Crime *GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE aeType, unsigned int aiCrime);
    unsigned short GetCrimeIndex(PackageNS::CRIME_TYPE aeType, Crime *apCrime);
    Crime *GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, unsigned short aiCrimeIndex);
    void UpdateTheCrimeList();
    int GetCrimeNumber() {
        return iCrimeNumber++;
    }
    void RemoveCrimeFactionCrime(TESFaction *apFaction);
    void RemoveActorInCombatFollowerFleeTargetLists(Actor *apActor);
    void RemoveActorInFollowerLists(Actor *);
    void RemoveActorInFleeList(Actor *);
    void BuildFollowerListRecursive(Actor *apActor, BSTArray<BSPointerHandle<Actor>> &aReturnArray);
    void RunActorUpdate(Actor *apActor, bool abOnlyPackages, float afTimeDelta);
    void RunActorUpdates(float afTimeDelta, bool abOnlyPackages);
    void QueueActorProcesses(BSJobs::JobList &arProcessJobList, BSJobs::JobList &arSGUpdateJobList);
    static void ResetJobs();
    void RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList);
    void UpdateClothLOD(Actor &arActor, const float aActorDistSqrFromPlayer, const float aInvThreadCount,
                        unsigned int &arClothInstanceCount, float &arCurrentClothTiming);
    void UpdateActorTransformWithFootIKResults();
    void FixupCollisionForLandedFlyingActors();
    unsigned int CountHighActors() { return HighActorHandleArray.QSize(); }
    static void UpdateActorAnimScenegraph(const NiPointer<Actor> &aspActor);
    BSPointerHandle<Actor> FindOwnerSellsObject(TESObjectREFR *pRef);
    void SpawnReferenceMuzzleFlash(Projectile *apProjectile, TESObjectREFR *apParentRef);
    void UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime);
    void RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef);
    void AddTempEffect(BSTempEffect *apTempEffect);
    void RemoveTempEffect(BSTempEffect *apTempEffect);
    void RemoveTempEffectsForCell(const TESObjectCELL *apCell);
    void RemoveParticleTempEffectsFor3D(NiAVObject *apFollow3D);
    void UpdateGlobalEffects(float afDeltaTime);
    void UpdateMagicEffects(float afDeltaTime);
    void UpdateInterfaceTempEffects(float afDeltaTime);
    void SuspendReferenceTempEffects(TESObjectREFR *ahReference);
    void SuspendReferenceTempEffects(BSPointerHandle<TESObjectREFR> ahReference);
    void KillInterfaceTempEffects();
    void FinishShaderEffect(TESObjectREFR *apEffectTarget, TESEffectShader *apShader);
    void FinishModelEffect(TESObjectREFR *apEffectTarget, BGSArtObject *apArt);
    BSTempEffect *GetTempEffect(unsigned int auiEffectID);
    void DetachTempEffects(bool abImmediate);
    static void Accumulate1stPersonEffects(BSTArray<NiPointer<NiAVObject>> &ar1stPersonObjects);
    void PrintLists(bool bdetection, int aiLevel);
    void PrintActorsInDialog();
    void StopAllActorsInDialog();
    void InitActorLeveledItems();
    bool AreHostileActorsNear(BSScrapArray<BSPointerHandle<Actor> > *apHostileActorArray);
    static int DistanceListCompareFn(const BSPointerHandle<Actor> &ahCompare1, const BSPointerHandle<Actor> &ahCompare2);
    void UnloadAllActorPermanentMagic();
    void ProcessHighActorsForFastTravel();
    void RemoveDetectionEventsOnActors();
    void AlertGuardsToPlayerResistingArrest(TESFaction *apFaction);
    int RequestHighestDetectionLevelAgainstActor(Actor *apActor, unsigned int &aruiLOSCount);
    void ClearCachedFactionFightReactions() const;
    void NotifyActorLoaded(Actor *apActor) const;
    void AlertActorsToDoorOpen(TESObjectREFR *apDoor);
    void CleanUpHandleListsAndMaps();
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    void SaveTempEffects(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadTempEffects(BGSLoadGameBuffer *apLoadGameBuffer);
    void FinishLoadTempEffects(BGSLoadGameBuffer *apLoadGameBuffer);
    void RevertTempEffects(BGSLoadGameBuffer *);
    const BSTArray<BSPointerHandle<Actor>> *QAllProcessArrays() const { return *AllProcessArrays; }
    const BSTArray<BSPointerHandle<Actor>> *QHighProcessArray() const {
        return &HighActorHandleArray;
    }
    const BSTArray<BSPointerHandle<Actor>> *QMiddleHighProcessArray() const { return &MiddleHighActorHandleArray; }
    const BSTArray<BSPointerHandle<Actor>> *QMiddleLowProcessArray() const { return &MiddleLowActorHandleArray; }
    const BSTArray<BSPointerHandle<Actor>> *QLowProcessArray() const { return &LowActorHandleArray; }
    void GetActorsWithinRangeOfReference(TESObjectREFR *apReference, float afRadius, BSScrapArray<NiPointer<Actor> > &aRetArray) const;
    void GetActorsWithinRangeOfPointFilter(const NiPoint3 &arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> > &aRetArray,
                                           ProcessLists::GetActorsFilter &arFilter) const;
    void GetActorsWithinRangeOfPointFilter(const NiPoint3 &arCenter, float afRadius, BSScrapArray<NiPointer<Actor> > &aRetArray,
                                           ProcessLists::GetActorsFilter &arFilter) const;
    void GetClosestActorWithinRangeOfPoint(const NiPoint3 &arCenter, float afRadius, NiPointer<Actor> &arOutActor) const;
    void GetActorsWithinRangeOfPoint(const NiPoint3 &arCenter, float afRadius, BSScrapArray<NiPointer<Actor> > &arRetArray) const;
    IMovementState *GetMovementState(unsigned int aID) const;
    void ForOneMovementController(unsigned int aID, IMovementControllerFunctor &arFunctor) const;
    template <class Functor>
    unsigned int GetNActorsCloseToPlayer(BSPointerHandle<Actor> *apContainer, unsigned int auiContainerSize, float afDistance,
                                         Functor *apFunc) {
        return ActorRelativeToPlayer::GetNActors(apContainer, auiContainerSize, afDistance, apFunc);
    }

    // These go on while the visitor returns true.
    template <class Functor>
    void ForAllProcessArrays(Functor &aVisitor) const {
        bool bcontinue = true;
        for (unsigned int i = 0; i < 4 && bcontinue; ++i) {
            const BSTArray<BSPointerHandle<Actor> > &processArray = *AllProcessArrays[i];
            for (unsigned int j = 0; j < processArray.QSize() && bcontinue; ++j)
                bcontinue = aVisitor(processArray.GetAt(j));
        }
    }
    template <class Functor>
    void ForHighProcessArray(Functor &aVisitor) const {
        bool bcontinue = true;
        for (unsigned int j = 0; j < HighActorHandleArray.QSize() && bcontinue; ++j)
            bcontinue = aVisitor(HighActorHandleArray.GetAt(j));
    }
    template <class Functor>
    void ForHighProcessArray(const Functor &aVisitor) const {
        bool bcontinue = true;
        for (unsigned int j = 0; j < HighActorHandleArray.QSize() && bcontinue; ++j)
            bcontinue = aVisitor(HighActorHandleArray.GetAt(j));
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachHighActor(const Functor &arFunctor) const {
        return HighActorHandleArray.ForEach([&](const BSPointerHandle<Actor> &arhActor) -> BSContainer::ForEachResult {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(arhActor);
            return spactor ? arFunctor(*spactor) : BSContainer::Continue;
        });
    }
    // The player and the actors with a high process
    template <class Functor>
    BSContainer::ForEachResult ForEachLoadedActor(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = arFunctor(pPlayer);
        if (eresult == BSContainer::Continue)
            eresult = HighActorHandleArray.ForEach([&](const BSPointerHandle<Actor> &arhActor) -> BSContainer::ForEachResult {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(arhActor);
                return spactor ? arFunctor(spactor) : BSContainer::Continue;
            });
        return eresult;
    }
    template <class Functor>
    void ForEachMagicTempEffect(Functor &aVisitor) const {
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        MagicEffectA.ForEach(aVisitor);
    }
    template <class Functor>
    void ForEachMagicTempEffect(const Functor &aVisitor) const {
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        MagicEffectA.ForEach(aVisitor);
    }
    template <class Functor>
    void ForEachGlobalEffect(const Functor &aVisitor) const {
        BSAutoLock<BSSpinLock> lock(GlobalEffectsLock);
        GlobalTempEffectA.ForEach(aVisitor);
    }
    template <class Functor>
    BSContainer::ForEachResult ForAllActors(const Functor &aVisitor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < 4 && eresult == BSContainer::Continue; ++i)
            eresult = AllProcessArrays[i]->ForEach(aVisitor);
        return eresult;
    }
    template <class Functor>
    BSContainer::ForEachResult ForAllActorsInProcessLevel(const Functor &aVisitor, PROCESS_TYPE aeLevel) const {
        BSASSERT(563, static_cast<unsigned int>(aeLevel) < 4, "Invalid process level passed to ForAllActorsInProcessLevel");
        return AllProcessArrays[aeLevel]->ForEach(aVisitor);
    }
    void ForEachMovementController(IMovementControllerNPCFunctor &arFunctor) const;
    void ForEachMovementController(IMovementControllerFunctor &arFunctor) const;
    void AddActorToInitPackageLocationsQueue(BSPointerHandle<Actor> ahActor);
    void AddActorToInitAnimPositionQueue(BSPointerHandle<Actor> ahActor);
    bool QInInitPackageLocationQueue(BSPointerHandle<Actor> ahActor) const;
    bool QInInitAnimationPositionQueue(BSPointerHandle<Actor> ahActor) const;
    void AddToSyncQueue(const BSTSmartPointer<SyncQueueObj> &arspQueueObj);
    BSTempEffect *FindBipedAnimHitEffect(BSPointerHandle<TESObjectREFR> ahActor, BGSArtObject *apArtObj);
    unsigned int QCurrentLowActor() const { return iCurrentLowActor; }
    unsigned int QCurrentMiddleHighActor() const { return iCurrentMiddleHighActor; }
    unsigned int QCurrentMiddleLowActor() const { return iCurrentMiddleLowActor; }
protected:
    void AddTempEffectNow(BSTempEffect *apTempEffect);
    void RemoveTempEffectNow(BSTempEffect *apTempEffect);
    void DoUpdateLowList(bool abCheckTime);
    void CountFullyEnabledHighProcessActors();
public:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor> hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
protected:
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor>> HighActorHandleArray;
    BSTArray<BSPointerHandle<Actor>> LowActorHandleArray;
    BSTArray<BSPointerHandle<Actor>> MiddleHighActorHandleArray;
    BSTArray<BSPointerHandle<Actor>> MiddleLowActorHandleArray;
    BSTArray<BSPointerHandle<Actor>> *AllProcessArrays[4];
    BSSimpleList<Crime *> *GlobalCrimeListArray[7];
    BSTArray<NiPointer<BSTempEffect>> GlobalTempEffectA;
    mutable BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect>> MagicEffectA;
    mutable BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect>> InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
    BSSimpleList<MuzzleFlash *> ReferenceMuzzleFlashList;
    BSTArray<BSPointerHandle<TESObjectREFR>> TempShouldMoveArray;
    BSSimpleList<BSPointerHandle<Actor> > AliveActorList;
    BSSimpleList<BSPointerHandle<Actor> > IdleChatterActorList;
    BSSimpleList<BSPointerHandle<Actor> > RandomDialogueActorList;
    BSTArray<BSPointerHandle<Actor>> InitPackageLocationsQueue;
    BSSpinLock PackageLocationsQueueLock;
    BSTArray<BSPointerHandle<Actor>> InitAnimPositionQueue;
    BSTArray<BSTSmartPointer<SyncQueueObj>> SyncPositionQueue;
    float fPlayerActionCommentTimer;
    float fPlayerKnockObjectCommentTimer;
    unsigned int iCurrentLowActor;
    unsigned int iCurrentMiddleHighActor;
    unsigned int iCurrentMiddleLowActor;
private:
    bool bRunSchedules;
    bool bRunMovement;
    bool bRunAnimations;
    bool bUpdateActorsInPlayerCell;
};
