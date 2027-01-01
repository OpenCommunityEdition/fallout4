#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.local.h"

namespace {

const char *GlobalTransitionDataQueuePolicy::QName() {
    return "DeferredDeleter:hkbBehaviorGraph::GlobalTransitionData";
}

bool BehaviorGraphSwapData::QInUse() const {
    return ucUseCount > 0 || bWaitingForRemove;
}

}  // namespace

BSBehaviorGraphSwapSingleton::~BSBehaviorGraphSwapSingleton() {}
