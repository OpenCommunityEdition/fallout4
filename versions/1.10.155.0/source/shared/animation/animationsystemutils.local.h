#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/iomanagerdef.h"

class BSFixedString;
class BShkbAnimationGraph;
struct SubgraphHandle;
namespace AnimationSystemUtils { struct ActiveSyncInfo; }

namespace {

struct WillEventChangeStateFunctor {
private:
    WillEventChangeStateFunctor(const WillEventChangeStateFunctor &);
public:
    WillEventChangeStateFunctor(const BSFixedString &, bool &);
    BSContainer::ForEachResult operator()(const BShkbAnimationGraph &);
private:
    WillEventChangeStateFunctor & operator=(const WillEventChangeStateFunctor &);
    const BSFixedString & rEventToCheck;  // 0x0
    bool & rbWillChangeState;  // 0x8
};

struct GetSyncInfoFunctor {
private:
    GetSyncInfoFunctor(const GetSyncInfoFunctor &);
public:
    GetSyncInfoFunctor(AnimationSystemUtils::ActiveSyncInfo &);
    BSContainer::ForEachResult operator()(const BShkbAnimationGraph &);
private:
    GetSyncInfoFunctor & operator=(const GetSyncInfoFunctor &);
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
    SubBehaviorLoadedQueryFunctor(const SubBehaviorLoadedQueryFunctor &);
public:
    SubBehaviorLoadedQueryFunctor(const BSTSmallArray<SubgraphHandle, 2> &, const IO_TASK_PRIORITY &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    bool QLoaded();
private:
    SubBehaviorLoadedQueryFunctor & operator=(const SubBehaviorLoadedQueryFunctor &);
    BSTSmallArray<SubgraphHandle, 2> HandleContainer;  // 0x0
    const IO_TASK_PRIORITY ePriorityC;  // 0x20
    bool bLoaded;  // 0x24
};

}  // namespace
