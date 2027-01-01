#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bssemaphore.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "shared/ai/packagedefs.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"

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
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, template <class> class U> class BSAutoLock;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSAutoLockDefaultPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }

class MobIterOperator {
public:
    virtual ~MobIterOperator();
    virtual void Operate(Actor *) = 0;
    MobIterOperator();
    void SetProcessType(PROCESS_TYPE aeType) { eType = aeType; }
    PROCESS_TYPE QProcessType() { return eType; }
protected:
    PROCESS_TYPE eType;  // 0x8
};

struct IMovementControllerNPCFunctor {
    virtual ~IMovementControllerNPCFunctor();
    virtual BSContainer::ForEachResult operator()(MovementControllerNPC &) = 0;
};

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
        virtual ~GetActorsFilter();
        virtual bool IsValid(Actor *) = 0;
    };
    struct ActorAndProcess {
        ActorAndProcess(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > & aspActor, AIProcess * apProcess, float afDelta);
        ActorAndProcess();
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;  // 0x0
        AIProcess * pProcess;  // 0x8
        float fDelta;  // 0x10
    };
    typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> TempEffectArray;
    ProcessLists();
    virtual ~ProcessLists();
    void AddReferenceUnique(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, PROCESS_TYPE aWhichList);
    void AddReference(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, PROCESS_TYPE aWhichList);
    void RemoveReference(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, PROCESS_TYPE aWhichList);
    void ChangeProcessLevel(TESObjectCELL * apCell, bool abChangeLevel, bool abForceLastSeenTime);
    void ProcessActorsAnimationPose(TESObjectCELL * apCell);
    bool GetUpdateInPlayerCell() { return bUpdateActorsInPlayerCell; }
    void SetUpdateInPlayerCell(bool abUpdate) { bUpdateActorsInPlayerCell = abUpdate; }
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    void ChangeProcessLevelTempList();
    void UpdateFollowerTempList();
    void UpdateProcessLists();
    void RemoveStaleHandles();
    void LowMovementMessages();
    void QueueLowMovementMessage(Actor & arActor);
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
    BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > * GetAliveActorList();
    void InsertAliveActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void RemoveAliveActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void CalculateAliveActorList();
    void PopIdleChatterActorList();
    void InsertIdleChatterActorList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void RemoveIdleChatterActorList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    bool IsIdleChatterActorListEmpty() const;
    bool IsInIdleChatterActorList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void PopRandomDialogueActorList();
    void InsertRandomDialogueActorList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void RemoveRandomDialogueActorList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    bool IsRandomDialogueActorListEmpty() const;
    bool IsInRandomDialogueActorList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void GetActorTargetinganObject(unsigned int aId, TESObjectREFR * apTarget, BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > & arOutArray);
    bool IsActorTargetingREFinPackage(const TESObjectREFR * apActor, PTYPE apType, bool bOnlyHigh);
    void NullOutActorsPackage(TESPackage * apPackage);
    void IterateMobs(MobIterOperator & arIterOp);
    void EnableAI(bool abEnable);
    void ToggleAI();
    void ToggleMovement();
    void ToggleAnimation();
    bool QRunSchedules() const { return bRunSchedules; }
    bool QRunMovement() const { return bRunMovement; }
    bool QRunAnimations() const { return bRunAnimations; }
    void UpdateHighListTargets();
    void NullOutTargetRef(TESObjectREFR * apRef, bool abDeleted);
    void NullOutActorInCrimeList(TESObjectREFR * apRef);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESFaction * apFaction, bool abDetection, bool abClosetoPlayer);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESNPC *, bool);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetOwnerIfStealingIsCrime(TESFaction * apFaction, TESNPC * apNpc, Crime * apCrime, bool abPlayerCriminal);
    void ReferDestructorNullOut(TESObjectREFR * apActor);
    float GetSystemTimeClock();
    void SetSystemTimeClock(float afvalue);
    void TurnOffMovementinHigh();
    int GetNumberOfActorsInHigh() { return iNumberHighActors; }
    int GetNumberOfFullyEnabledActorsInHigh() { return iNumberFullyEnabledHighActors; }
    void StopCombatandAlarmonActor(Actor * apActor, bool bNotAlarm);
    void StopCombatandAlarmonPlayerTeammates();
    bool GetAlarmRunningOnPlayer() const;
    void AddActorToTempChangeList(Actor * apActor);
    void RemoveActorFromTempChangeList(Actor * apActor);
    void LockTempChangeList(BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> & arLock);
    void MoveActorsToJailMarker(TESObjectREFR * apDoor, TESObjectREFR * apMarkercheck, bool abSetWaiting);
    void MoveActorsToReference(TESObjectREFR * apMarker, bool abCommandedUseHorseMarker, TESObjectREFR * apHorseMarker);
    void MoveFollowersOnToPlayer();
    void UpdateFollowersPackages();
    void AddtoGlobalCrimeList(Crime * apCrime);
    BSSimpleList<Crime *> * RemoveCrimesForYieldCheck(float afTime);
    bool IsCrimeinGlobalCrimeList(Actor *, Actor *, Actor *, PackageNS::CRIME_TYPE, TESForm *, unsigned int);
    bool IsCrimeinGlobalCrimeList(Crime * apCrime);
    void RemoveCrimeGlobalCrimeList(Crime * apCrime);
    void RemoveAllCrimesforAnActor(Actor * apActor);
    bool IsEnemyFactionofOtherCrime(TESFaction * apFaction, Crime * apCrime);
    int GetNumberofCrimes(PackageNS::CRIME_TYPE aeType, Actor * apActor);
    Crime * GetCrimeinGlobalCrimeList(Actor * apCriminal, TESObjectREFR * apVictim, PackageNS::CRIME_TYPE aeType);
    Crime * GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE aeType, unsigned int aiCrime);
    unsigned short GetCrimeIndex(PackageNS::CRIME_TYPE aeType, Crime * apCrime);
    Crime * GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, unsigned short aiCrimeIndex);
    void UpdateTheCrimeList();
    int GetCrimeNumber() {
        iCrimeNumber = iCrimeNumber + 1;
        return iCrimeNumber;
    }
    void RemoveCrimeFactionCrime(TESFaction * apFaction);
    void RemoveActorInCombatFollowerFleeTargetLists(Actor * apActor);
    void RemoveActorInFollowerLists(Actor *);
    void RemoveActorInFleeList(Actor *);
    void BuildFollowerListRecursive(Actor * apActor, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> & aReturnArray);
    void RunActorUpdate(Actor * apActor, bool abOnlyPackages, float afTimeDelta);
    void RunActorUpdates(float afTimeDelta, bool abOnlyPackages);
    void QueueActorProcesses(BSJobs::JobList & arProcessJobList, BSJobs::JobList & arSGUpdateJobList);
    static void ResetJobs();
    void RunActorPrePhysicsUpdates(BSJobs::JobList & arJobList);
    void UpdateClothLOD(Actor & arActor, const float aActorDistSqrFromPlayer, const float aInvThreadCount, unsigned int & arClothInstanceCount, float & arCurrentClothTiming);
    void UpdateActorTransformWithFootIKResults();
    void FixupCollisionForLandedFlyingActors();
    unsigned int CountHighActors();
    static void UpdateActorAnimScenegraph(const NiPointer<Actor> & aspActor);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FindOwnerSellsObject(TESObjectREFR * pRef);
    void SpawnReferenceMuzzleFlash(Projectile * apProjectile, TESObjectREFR * apParentRef);
    void UpdateReferenceMuzzleFlashes(BSJobs::JobList & arJobList, float afDeltaTime);
    void RemoveReferenceMuzzleFlash(TESObjectREFR * apParentRef);
    void AddTempEffect(BSTempEffect * apTempEffect);
    void RemoveTempEffect(BSTempEffect * apTempEffect);
    void RemoveTempEffectsForCell(const TESObjectCELL * apCell);
    void RemoveParticleTempEffectsFor3D(NiAVObject * apFollow3D);
    void UpdateGlobalEffects(float afDeltaTime);
    void UpdateMagicEffects(float afDeltaTime);
    void UpdateInterfaceTempEffects(float afDeltaTime);
    void SuspendReferenceTempEffects(TESObjectREFR * ahReference);
    void SuspendReferenceTempEffects(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReference);
    void KillInterfaceTempEffects();
    void FinishShaderEffect(TESObjectREFR * apEffectTarget, TESEffectShader * apShader);
    void FinishModelEffect(TESObjectREFR * apEffectTarget, BGSArtObject * apArt);
    BSTempEffect * GetTempEffect(unsigned int auiEffectID);
    void DetachTempEffects(bool abImmediate);
    static void Accumulate1stPersonEffects(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & ar1stPersonObjects);
    void PrintLists(bool bdetection, int aiLevel);
    void PrintActorsInDialog();
    void StopAllActorsInDialog();
    void InitActorLeveledItems();
    bool AreHostileActorsNear(BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > * apHostileActorArray);
    static int DistanceListCompareFn(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & ahCompare1, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & ahCompare2);
    void UnloadAllActorPermanentMagic();
    void ProcessHighActorsForFastTravel();
    void RemoveDetectionEventsOnActors();
    void AlertGuardsToPlayerResistingArrest(TESFaction * apFaction);
    int RequestHighestDetectionLevelAgainstActor(Actor * apActor, unsigned int & aruiLOSCount);
    void ClearCachedFactionFightReactions() const;
    void NotifyActorLoaded(Actor * apActor) const;
    void AlertActorsToDoorOpen(TESObjectREFR * apDoor);
    void CleanUpHandleListsAndMaps();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    void SaveTempEffects(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadTempEffects(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadTempEffects(BGSLoadGameBuffer * apLoadGameBuffer);
    void RevertTempEffects(BGSLoadGameBuffer *);
    const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * QAllProcessArrays() const;
    const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * QHighProcessArray() const {
        return &HighActorHandleArray;
    }
    const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * QMiddleHighProcessArray() const;
    const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * QMiddleLowProcessArray() const;
    const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * QLowProcessArray() const;
    void GetActorsWithinRangeOfReference(TESObjectREFR * apReference, float afRadius, BSScrapArray<NiPointer<Actor> > & aRetArray) const;
    void GetActorsWithinRangeOfPointFilter(const NiPoint3 & arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> > & aRetArray, ProcessLists::GetActorsFilter & arFilter) const;
    void GetActorsWithinRangeOfPointFilter(const NiPoint3 & arCenter, float afRadius, BSScrapArray<NiPointer<Actor> > & aRetArray, ProcessLists::GetActorsFilter & arFilter) const;
    void GetClosestActorWithinRangeOfPoint(const NiPoint3 & arCenter, float afRadius, NiPointer<Actor> & arOutActor) const;
    void GetActorsWithinRangeOfPoint(const NiPoint3 & arCenter, float afRadius, BSScrapArray<NiPointer<Actor> > & arRetArray) const;
    IMovementState * GetMovementState(unsigned int aID) const;
    void ForOneMovementController(unsigned int aID, IMovementControllerFunctor & arFunctor) const;
    void ForEachMovementController(IMovementControllerNPCFunctor & arFunctor) const;
    void ForEachMovementController(IMovementControllerFunctor & arFunctor) const;
    void AddActorToInitPackageLocationsQueue(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void AddActorToInitAnimPositionQueue(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    bool QInInitPackageLocationQueue(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    bool QInInitAnimationPositionQueue(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    void AddToSyncQueue(const BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> & arspQueueObj);
    BSTempEffect * FindBipedAnimHitEffect(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, BGSArtObject * apArtObj);
    unsigned int QCurrentLowActor() const;
    unsigned int QCurrentMiddleHighActor() const;
    unsigned int QCurrentMiddleLowActor() const;
protected:
    void AddTempEffectNow(BSTempEffect * apTempEffect);
    void RemoveTempEffectNow(BSTempEffect * apTempEffect);
    void DoUpdateLowList(bool abCheckTime);
    void CountFullyEnabledHighProcessActors();
public:
    BSSemaphore MovementSyncSema;  // 0x10
    float fCrimeUpdateTimer;  // 0x18
    float fRemoveExcessDeadTimer;  // 0x1c
    int iNumberHighActors;  // 0x20
    int iNumberFullyEnabledHighActors;  // 0x24
    int iCrimeNumber;  // 0x28
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;  // 0x2c
    bool bRunDetection;  // 0x30
    bool bShowDetectionStats;  // 0x31
    bool bProcessHigh;  // 0x32
    bool bProcessLow;  // 0x33
    bool bProcessMHigh;  // 0x34
    bool bProcessMLow;  // 0x35
    bool bProcessSche;  // 0x36
    bool bShowSubtitle;  // 0x37
    bool bUpdatingLowList;  // 0x38
protected:
    float fSecondsPassedNoProcess;  // 0x3c
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;  // 0x40
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> LowActorHandleArray;  // 0x58
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MiddleHighActorHandleArray;  // 0x70
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MiddleLowActorHandleArray;  // 0x88
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * AllProcessArrays[4];  // 0xa0
    BSSimpleList<Crime *> * GlobalCrimeListArray[7];  // 0xc0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> GlobalTempEffectA;  // 0xf8
    BSSpinLock GlobalEffectsLock;  // 0x110
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> MagicEffectA;  // 0x118
    BSSpinLock MagicEffectsLock;  // 0x130
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> InterfaceEffectA;  // 0x138
    BSSpinLock InterfaceEffectsLock;  // 0x150
    BSSimpleList<MuzzleFlash *> ReferenceMuzzleFlashList;  // 0x158
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> TempShouldMoveArray;  // 0x168
    BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > AliveActorList;  // 0x180
    BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > IdleChatterActorList;  // 0x190
    BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > RandomDialogueActorList;  // 0x1a0
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> InitPackageLocationsQueue;  // 0x1b0
    BSSpinLock PackageLocationsQueueLock;  // 0x1c8
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> InitAnimPositionQueue;  // 0x1d0
    BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> SyncPositionQueue;  // 0x1e8
    float fPlayerActionCommentTimer;  // 0x200
    float fPlayerKnockObjectCommentTimer;  // 0x204
    unsigned int iCurrentLowActor;  // 0x208
    unsigned int iCurrentMiddleHighActor;  // 0x20c
    unsigned int iCurrentMiddleLowActor;  // 0x210
private:
    bool bRunSchedules;  // 0x214
    bool bRunMovement;  // 0x215
    bool bRunAnimations;  // 0x216
    bool bUpdateActorsInPlayerCell;  // 0x217
};
