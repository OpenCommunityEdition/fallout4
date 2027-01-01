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

namespace `anonymous-namespace' {

struct PushMatchingEffectsFunctor {
    PushMatchingEffectsFunctor(BSTempEffect *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSTempEffect * pEffect;  // 0x0
};

struct PopMatchingEffectsFunctor {
    PopMatchingEffectsFunctor(BSTempEffect *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSTempEffect * pEffect;  // 0x0
};

struct RemoveMatchingCellFunctor {
    RemoveMatchingCellFunctor(const TESObjectCELL *);
    bool operator()(BSTempEffect *) const;
    const TESObjectCELL * pCell;  // 0x0
};

struct UpdateAndRemoveFunctor {
    UpdateAndRemoveFunctor(float);
    bool operator()(BSTempEffect *) const;
    float fDeltaTime;  // 0x0
};

struct FindTempEffectFunctor {
    FindTempEffectFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BGSArtObject *);
    FindTempEffectFunctor(unsigned int);
    void Reset();
    BSContainer::ForEachResult operator()(BSTempEffect *);
    BSTempEffect * QResult();
private:
    unsigned int uiEffectID;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x4
    BGSArtObject * pArtObj;  // 0x8
    BSTempEffect * pResult;  // 0x10
};

struct SuspendReferenceTempEffectFunctor {
    SuspendReferenceTempEffectFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;  // 0x0
};

struct DetachTempEffectFunctor {
    DetachTempEffectFunctor(bool);
    BSContainer::ForEachResult operator()(BSTempEffect *) const;
private:
    bool bImmediate;  // 0x0
};

struct PackageLocationsAwaitingPaths {
    `anonymous-namespace'::PackageLocationsAwaitingPaths & operator=(const `anonymous-namespace'::PackageLocationsAwaitingPaths &);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;  // 0x10
};

}  // namespace `anonymous-namespace'

namespace ActorRelativeToPlayer {

class Entry {
public:
    void Set(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle, float afDist);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QHandle() const;
    float QDistance() const;
    bool operator<(float afDist) const;
    bool operator>(float afDist) const;
    bool operator==(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle) const;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;  // 0x0
    float fDistance;  // 0x4
};

}  // namespace ActorRelativeToPlayer

class LowListIndex {
public:
    LowListIndex(float aTimeout, float aHour, bool abSleeping, float aDelta, unsigned int aCount);
    LowListIndex();
    ~LowListIndex();
    static bool Next(unsigned int & arIndex);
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
    NiPointer<Actor> spActor;  // 0x0
    float fDelta;  // 0x8
    bool bRunMovement;  // 0xc
};

struct MFJobData {
    MFJobData(MuzzleFlash * apFlash, float afDeltaTime, bool abRemoved);
    void Process();
    MuzzleFlash * pFlash;  // 0x0
    float fDeltaTime;  // 0x8
    bool bRemoved;  // 0xc
};

}  // namespace ProcessListJobs

namespace `anonymous-namespace' {

struct ProcessActorsAnimationPoseFunctor {
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
};

struct ChangeProcessLevelFunctor {
    ChangeProcessLevelFunctor(bool, bool);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &);
    bool QStartOver() const;
    BSScrapArray<Actor *> ActorForTempchange;  // 0x0
private:
    bool bStartOver;  // 0x20
    bool bForceLastTimeSeen;  // 0x21
    bool bChangeLevel;  // 0x22
};

}  // namespace `anonymous-namespace'

struct EffectTaskData {
    EffectTaskData(BSTempEffect *, float, bool, bool);
    EffectTaskData();
    BSTempEffect * pTempEffect;  // 0x0
    float fDeltaTime;  // 0x8
    bool bGlobal;  // 0xc
    bool bRemove;  // 0xd
};

namespace `anonymous-namespace' {

class CountSavedTempEffectsVisitor {
public:
    CountSavedTempEffectsVisitor();
    unsigned int QCount() const;
    BSContainer::ForEachResult operator()(NiPointer<BSTempEffect> &);
private:
    unsigned int uiCount;  // 0x0
};

class SaveTempEffectVisitor {
public:
    SaveTempEffectVisitor(BGSSaveGameBuffer *);
    BSContainer::ForEachResult operator()(NiPointer<BSTempEffect> &);
private:
    BGSSaveGameBuffer * pSaveGameBuffer;  // 0x0
};

class FinishLoadTempEffectVisitor {
public:
    FinishLoadTempEffectVisitor(BGSLoadGameBuffer *);
    BSContainer::ForEachResult operator()(NiPointer<BSTempEffect> &);
private:
    BGSLoadGameBuffer * pLoadGameBuffer;  // 0x0
};

}  // namespace `anonymous-namespace'

class ProcessListMovementInterface : public IMovementFormIDManager {
    virtual IMovementState * GetMovementState(unsigned int aID) const;
    virtual void ForOneMovementController(unsigned int aID, IMovementControllerFunctor & arFunctor) const;
    virtual void ForEachMovementController(IMovementControllerFunctor & arFunctor) const;
    virtual bool IsPlayerWaiting() const;
};

namespace `anonymous-namespace' {

struct GetActorsbyNumericIDFunctor {
private:
    GetActorsbyNumericIDFunctor(const `anonymous-namespace'::GetActorsbyNumericIDFunctor &);
public:
    GetActorsbyNumericIDFunctor(unsigned int *, unsigned int);
    void operator()(const NiPointer<Actor> &, float);
private:
    `anonymous-namespace'::GetActorsbyNumericIDFunctor & operator=(const `anonymous-namespace'::GetActorsbyNumericIDFunctor &);
    unsigned int * pRetArray;  // 0x0
    unsigned int uiCurr;  // 0x8
    unsigned int uiMax;  // 0xc
    BSScrapArray<float> LengthsSquaredA;  // 0x10
};

template <class T>
struct GetActorsbyPtrFunctor {
    // TODO GetActorsbyPtrFunctor: DEPENDENT GetActorsbyPtrFunctor(BSTArray<NiPointer<Actor>, T> &)
    // TODO operator(): DEPENDENT operator()(const NiPointer<Actor> &, DEPENDENT)
private:
    `anonymous-namespace'::GetActorsbyPtrFunctor<T> & operator=(const `anonymous-namespace'::GetActorsbyPtrFunctor<T> &);
public:
    BSTArray<NiPointer<Actor>, T> & rRetArray;
};

template <class T>
struct GetActorsbyPtrFunctorFilter {
    // TODO GetActorsbyPtrFunctorFilter: DEPENDENT GetActorsbyPtrFunctorFilter(BSTArray<NiPointer<Actor>, T> &, ProcessLists::GetActorsFilter &)
    // TODO operator(): DEPENDENT operator()(const NiPointer<Actor> &, DEPENDENT)
private:
    `anonymous-namespace'::GetActorsbyPtrFunctorFilter<T> & operator=(const `anonymous-namespace'::GetActorsbyPtrFunctorFilter<T> &);
public:
    BSTArray<NiPointer<Actor>, T> & rRetArray;
    ProcessLists::GetActorsFilter & rFilter;
};

template <class T>
struct GetActorsAsREFRsbyPtrFunctorFilter {
    // TODO GetActorsAsREFRsbyPtrFunctorFilter: DEPENDENT GetActorsAsREFRsbyPtrFunctorFilter(BSTArray<NiPointer<TESObjectREFR>, T> &, ProcessLists::GetActorsFilter &)
    // TODO operator(): DEPENDENT operator()(const NiPointer<Actor> &, DEPENDENT)
private:
    `anonymous-namespace'::GetActorsAsREFRsbyPtrFunctorFilter<T> & operator=(const `anonymous-namespace'::GetActorsAsREFRsbyPtrFunctorFilter<T> &);
public:
    BSTArray<NiPointer<TESObjectREFR>, T> & rRetArray;
    ProcessLists::GetActorsFilter & rFilter;
};

struct GetClosestActorPtrFunctor {
    GetClosestActorPtrFunctor(NiPointer<Actor> &);
    void operator()(const NiPointer<Actor> &, float);
private:
    `anonymous-namespace'::GetClosestActorPtrFunctor & operator=(const `anonymous-namespace'::GetClosestActorPtrFunctor &);
    NiPointer<Actor> & rOutPtr;  // 0x0
    float fClosestActorDistSqr;  // 0x8
};

struct MovementControllerAIAdapter : public IMovementControllerNPCFunctor {
private:
    MovementControllerAIAdapter(const `anonymous-namespace'::MovementControllerAIAdapter &);
public:
    MovementControllerAIAdapter(IMovementControllerFunctor &);
    virtual BSContainer::ForEachResult operator()(MovementControllerNPC &);
private:
    const `anonymous-namespace'::MovementControllerAIAdapter & operator=(const `anonymous-namespace'::MovementControllerAIAdapter &);
    IMovementControllerFunctor & rFunctor;  // 0x8
};

}  // namespace `anonymous-namespace'
