#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/iomanagerdef.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"

class AIProcess;
class Actor;
class BSFixedString;
class BShkbAnimationGraph;
class IKeywordFormBase;
class TESRace;
class hkQsTransformf;
class hkbContext;
struct BSTObjectArenaScrapAlloc;
struct SubGraphData;
struct SubgraphHandle;
struct SubgraphIdentifier;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTTuple;
template <class T, int U> class BSTSmallArray;
template <class T> class BSScrapArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace `anonymous-namespace' {

class BSRagdollDriverInterface : public BSIRagdollDriverSingleton, public BSTSingletonSDM<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSRagdollDriverInterface();
    virtual ~BSRagdollDriverInterface();
    static void InitSDM();
    static void KillSDM();
private:
    virtual void TransformWorldSpacePoseToCharacterWorldSpaceImpl(const hkbContext &, hkQsTransformf *, const unsigned int);
    virtual void TransformCharacterWorldSpacePoseToWorldSpaceImpl(const hkbContext &, hkQsTransformf *, const unsigned int);
    virtual short GetRagdollBoneIndexImpl(const hkbContext &, short);
};

struct SubBehaviorLoadingFunctor {
private:
    SubBehaviorLoadingFunctor(const `anonymous-namespace'::SubBehaviorLoadingFunctor &);
public:
    SubBehaviorLoadingFunctor(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32> &, const TESRace &, const BGSAnimationSubGraphDataSingleton::Role &, const Actor &, const BSScrapArray<const IKeywordFormBase *> &, const IO_TASK_PRIORITY &, BSTSmallArray<SubgraphHandle, 2> &, BSTSmallArray<SubgraphIdentifier, 2> &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    bool QSuccess() const;
private:
    `anonymous-namespace'::SubBehaviorLoadingFunctor & operator=(const `anonymous-namespace'::SubBehaviorLoadingFunctor &);
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32> & rIdleManagerRootsA;  // 0x0
    const TESRace & rRaceC;  // 0x8
    const BGSAnimationSubGraphDataSingleton::Role eRoleC;  // 0x10
    const Actor & rActorC;  // 0x18
    const BSScrapArray<const IKeywordFormBase *> & rTargetAC;  // 0x20
    const IO_TASK_PRIORITY ePriorityC;  // 0x28
    BSTSmallArray<SubgraphHandle, 2> & rHandleContainer;  // 0x30
    BSTSmallArray<SubgraphIdentifier, 2> & rIDContainer;  // 0x38
    bool bThird;  // 0x40
    bool bSuccess;  // 0x41
};

template <class T>
struct SubgraphDataLoadingFunctor {
private:
    SubgraphDataLoadingFunctor(const `anonymous-namespace'::SubgraphDataLoadingFunctor<T> &);
public:
    SubgraphDataLoadingFunctor(const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &, const IO_TASK_PRIORITY &, AIProcess *, T &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    bool QSuccess() const;
private:
    `anonymous-namespace'::SubgraphDataLoadingFunctor<T> & operator=(const `anonymous-namespace'::SubgraphDataLoadingFunctor<T> &);
    const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> & rDataToLoadA;
    AIProcess * pProcess;
    T & rLoadedHandleA;
    const IO_TASK_PRIORITY ePriorityC;
    bool bFirst;
    bool bSuccess;
};

struct SubBehaviorReleaseFunctor {
private:
    SubBehaviorReleaseFunctor(const `anonymous-namespace'::SubBehaviorReleaseFunctor &);
public:
    SubBehaviorReleaseFunctor(BSTSmallArray<SubgraphHandle, 2> &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::SubBehaviorReleaseFunctor & operator=(const `anonymous-namespace'::SubBehaviorReleaseFunctor &);
    BSTSmallArray<SubgraphHandle, 2> & rHandleContainer;  // 0x0
};

}  // namespace `anonymous-namespace'
