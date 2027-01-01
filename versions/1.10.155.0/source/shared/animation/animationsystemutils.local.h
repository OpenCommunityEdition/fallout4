#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/iomanagerdef.h"

class BSFixedString;
class BShkbAnimationGraph;
struct SubgraphHandle;
namespace AnimationSystemUtils { struct ActiveSyncInfo; }

namespace `anonymous-namespace' {

struct WillEventChangeStateFunctor {
private:
    WillEventChangeStateFunctor(const `anonymous-namespace'::WillEventChangeStateFunctor &);
public:
    WillEventChangeStateFunctor(const BSFixedString &, bool &);
    BSContainer::ForEachResult operator()(const BShkbAnimationGraph &);
private:
    `anonymous-namespace'::WillEventChangeStateFunctor & operator=(const `anonymous-namespace'::WillEventChangeStateFunctor &);
    const BSFixedString & rEventToCheck;  // 0x0
    bool & rbWillChangeState;  // 0x8
};

struct GetSyncInfoFunctor {
private:
    GetSyncInfoFunctor(const `anonymous-namespace'::GetSyncInfoFunctor &);
public:
    GetSyncInfoFunctor(AnimationSystemUtils::ActiveSyncInfo &);
    BSContainer::ForEachResult operator()(const BShkbAnimationGraph &);
private:
    `anonymous-namespace'::GetSyncInfoFunctor & operator=(const `anonymous-namespace'::GetSyncInfoFunctor &);
public:
    AnimationSystemUtils::ActiveSyncInfo & SyncInfo;  // 0x0
};

struct GraphInTransitionFunctor {
    GraphInTransitionFunctor();
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    bool bInTransition;  // 0x0
};

struct SubBehaviorLoadedQueryFunctor {
private:
    SubBehaviorLoadedQueryFunctor(const `anonymous-namespace'::SubBehaviorLoadedQueryFunctor &);
public:
    SubBehaviorLoadedQueryFunctor(const BSTSmallArray<SubgraphHandle, 2> &, const IO_TASK_PRIORITY &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    bool QLoaded();
private:
    `anonymous-namespace'::SubBehaviorLoadedQueryFunctor & operator=(const `anonymous-namespace'::SubBehaviorLoadedQueryFunctor &);
    BSTSmallArray<SubgraphHandle, 2> HandleContainer;  // 0x0
    const IO_TASK_PRIORITY ePriorityC;  // 0x20
    bool bLoaded;  // 0x24
};

}  // namespace `anonymous-namespace'
