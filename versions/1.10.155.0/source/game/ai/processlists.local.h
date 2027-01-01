#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSArtObject;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSActorPathingMessageQueue;
class BSEventFlag;
class BSTempEffect;
class MovementControllerNPC;
class MuzzleFlash;
class PathingRequestClosePoint;
class PeriodicUpdateTimer;
class TESObjectCELL;
class TESObjectREFR;
struct IMovementControllerFunctor;
struct IMovementState;
template <class T, class U> class BSTArray;
template <class T> class BSTAtomicValue;
template <class T> class BSTWrappingIndex;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct PushMatchingEffectsFunctor {
    PushMatchingEffectsFunctor(BSTempEffect *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSTempEffect *pEffect;
};

struct PopMatchingEffectsFunctor {
    PopMatchingEffectsFunctor(BSTempEffect *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSTempEffect *pEffect;
};

struct RemoveMatchingCellFunctor {
    RemoveMatchingCellFunctor(const TESObjectCELL *);
    bool operator()(BSTempEffect *) const;
    const TESObjectCELL *pCell;
};

struct UpdateAndRemoveFunctor {
    UpdateAndRemoveFunctor(float);
    bool operator()(BSTempEffect *) const;
    float fDeltaTime;
};

struct FindTempEffectFunctor {
    FindTempEffectFunctor(BSPointerHandle<TESObjectREFR>, BGSArtObject *);
    FindTempEffectFunctor(unsigned int);
    void Reset();
    BSContainer::ForEachResult operator()(BSTempEffect *);
    BSTempEffect *QResult();
private:
    unsigned int uiEffectID;
    BSPointerHandle<TESObjectREFR> hActor;
    BGSArtObject *pArtObj;
    BSTempEffect *pResult;
};

struct SuspendReferenceTempEffectFunctor {
    SuspendReferenceTempEffectFunctor(BSPointerHandle<TESObjectREFR>);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSPointerHandle<TESObjectREFR> hReference;
};

struct DetachTempEffectFunctor {
    DetachTempEffectFunctor(bool);
    BSContainer::ForEachResult operator()(BSTempEffect *) const;
private:
    bool bImmediate;
};

struct PackageLocationsAwaitingPaths {
    PackageLocationsAwaitingPaths &operator=(const PackageLocationsAwaitingPaths &);
    BSPointerHandle<Actor> hActor;
    BSTSmartPointer<PathingRequestClosePoint> spRequest;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
};

}  // namespace

namespace ActorRelativeToPlayer {

class Entry {
public:
    void Set(BSPointerHandle<Actor> ahHandle, float afDist);
    BSPointerHandle<Actor> QHandle() const;
    float QDistance() const;
    bool operator<(float afDist) const;
    bool operator>(float afDist) const;
    bool operator==(BSPointerHandle<Actor> ahHandle) const;
private:
    BSPointerHandle<Actor> hHandle;
    float fDistance;
};

}  // namespace ActorRelativeToPlayer

class LowListIndex {
public:
    LowListIndex(float aTimeout, float aHour, bool abSleeping, float aDelta, unsigned int aCount);
    LowListIndex();
    ~LowListIndex();
    static bool Next(unsigned int &arIndex);
    static void Reset();
    static void WaitReady();
    static void SetReady();
    static bool IsDone();
    static unsigned int QIndex();
    static float QHour();
    static float QDelta();
    static bool QSleeping();
    static void Start();
    static void End();
    static bool CheckTime(bool abCheckTime);
    static void WaitAllDone();
private:
    static PeriodicUpdateTimer Timer;
    static BSTWrappingIndex<unsigned int> Wrapper;
    static BSEventFlag StartEvent;
    static BSEventFlag EndEvent;
    static BSTAtomicValue<unsigned int> Active;
    static float Hour;
    static float Delta;
    static bool bSleeping;
    static bool bTimeout;
};

namespace ProcessListJobs {

struct ActorProcessData {
    ActorProcessData();
    void Process() const;
    void SGUpdate();
    NiPointer<Actor> spActor;
    float fDelta;
    bool bRunMovement;
};

struct MFJobData {
    MFJobData(MuzzleFlash *apFlash, float afDeltaTime, bool abRemoved);
    void Process();
    MuzzleFlash *pFlash;
    float fDeltaTime;
    bool bRemoved;
};

}  // namespace ProcessListJobs

namespace {

struct ProcessActorsAnimationPoseFunctor {
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
};

struct ChangeProcessLevelFunctor {
    ChangeProcessLevelFunctor(bool, bool);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &);
    bool QStartOver() const;
    BSScrapArray<Actor *> ActorForTempchange;
private:
    bool bStartOver;
    bool bForceLastTimeSeen;
    bool bChangeLevel;
};

}  // namespace

struct EffectTaskData {
    EffectTaskData(BSTempEffect *, float, bool, bool);
    EffectTaskData();
    BSTempEffect *pTempEffect;
    float fDeltaTime;
    bool bGlobal;
    bool bRemove;
};

namespace {

class CountSavedTempEffectsVisitor {
public:
    CountSavedTempEffectsVisitor();
    unsigned int QCount() const;
    BSContainer::ForEachResult operator()(NiPointer<BSTempEffect> &);
private:
    unsigned int uiCount;
};

class SaveTempEffectVisitor {
public:
    SaveTempEffectVisitor(BGSSaveGameBuffer *);
    BSContainer::ForEachResult operator()(NiPointer<BSTempEffect> &);
private:
    BGSSaveGameBuffer *pSaveGameBuffer;
};

class FinishLoadTempEffectVisitor {
public:
    FinishLoadTempEffectVisitor(BGSLoadGameBuffer *);
    BSContainer::ForEachResult operator()(NiPointer<BSTempEffect> &);
private:
    BGSLoadGameBuffer *pLoadGameBuffer;
};

}  // namespace

class ProcessListMovementInterface : public IMovementFormIDManager {
    virtual IMovementState *GetMovementState(unsigned int aID) const;
    virtual void ForOneMovementController(unsigned int aID, IMovementControllerFunctor &arFunctor) const;
    virtual void ForEachMovementController(IMovementControllerFunctor &arFunctor) const;
    virtual bool IsPlayerWaiting() const;
};

namespace {

struct GetActorsbyNumericIDFunctor {
private:
    GetActorsbyNumericIDFunctor(const GetActorsbyNumericIDFunctor &);
public:
    GetActorsbyNumericIDFunctor(unsigned int *, unsigned int);
    void operator()(const NiPointer<Actor> &, float);
private:
    GetActorsbyNumericIDFunctor &operator=(const GetActorsbyNumericIDFunctor &);
    unsigned int *pRetArray;
    unsigned int uiCurr;
    unsigned int uiMax;
    BSScrapArray<float> LengthsSquaredA;
};

template <class T>
struct GetActorsbyPtrFunctor {
    GetActorsbyPtrFunctor(BSTArray<NiPointer<Actor>, T> &arRetArray) : rRetArray(arRetArray) {}
    void operator()(const NiPointer<Actor> &arspActor, float) {
        rRetArray.Add(arspActor);
    }
private:
    GetActorsbyPtrFunctor<T> &operator=(const GetActorsbyPtrFunctor<T> &);
public:
    BSTArray<NiPointer<Actor>, T> &rRetArray;
};

template <class T>
struct GetActorsbyPtrFunctorFilter {
    GetActorsbyPtrFunctorFilter(BSTArray<NiPointer<Actor>, T> &arRetArray,
                                ProcessLists::GetActorsFilter &arFilter) : rRetArray(arRetArray), rFilter(arFilter) {}
    void operator()(const NiPointer<Actor> &arspActor, float) {
        if (rFilter.IsValid(arspActor))
            rRetArray.Add(arspActor);
    }
private:
    GetActorsbyPtrFunctorFilter<T> &operator=(const GetActorsbyPtrFunctorFilter<T> &);
public:
    BSTArray<NiPointer<Actor>, T> &rRetArray;
    ProcessLists::GetActorsFilter &rFilter;
};

template <class T>
struct GetActorsAsREFRsbyPtrFunctorFilter {
    GetActorsAsREFRsbyPtrFunctorFilter(BSTArray<NiPointer<TESObjectREFR>, T> &arRetArray,
                                       ProcessLists::GetActorsFilter &arFilter) : rRetArray(arRetArray), rFilter(arFilter) {}
    void operator()(const NiPointer<Actor> &arspActor, float) {
        if (rFilter.IsValid(arspActor))
            rRetArray.Add(NiPointer<TESObjectREFR>(arspActor));
    }
private:
    GetActorsAsREFRsbyPtrFunctorFilter<T> &operator=(const GetActorsAsREFRsbyPtrFunctorFilter<T> &);
public:
    BSTArray<NiPointer<TESObjectREFR>, T> &rRetArray;
    ProcessLists::GetActorsFilter &rFilter;
};

struct GetClosestActorPtrFunctor {
    GetClosestActorPtrFunctor(NiPointer<Actor> &);
    void operator()(const NiPointer<Actor> &, float);
private:
    GetClosestActorPtrFunctor &operator=(const GetClosestActorPtrFunctor &);
    NiPointer<Actor> &rOutPtr;
    float fClosestActorDistSqr;
};

struct MovementControllerAIAdapter : public IMovementControllerNPCFunctor {
private:
    MovementControllerAIAdapter(const MovementControllerAIAdapter &);
public:
    MovementControllerAIAdapter(IMovementControllerFunctor &);
    virtual BSContainer::ForEachResult operator()(MovementControllerNPC &);
private:
    const MovementControllerAIAdapter &operator=(const MovementControllerAIAdapter &);
    IMovementControllerFunctor &rFunctor;
};

}  // namespace
