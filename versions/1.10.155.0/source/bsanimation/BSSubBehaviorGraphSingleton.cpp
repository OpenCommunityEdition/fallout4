#include "bsanimation/bssubbehaviorgraphsingleton.local.h"
#include "bsmain/bsqueuedresourcecollection.h"

namespace {

const char *BSSubBehaviorGraphSingletonDataQueuePolicy::QName() {
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}

LoadAppropriateDataFunctor::LoadAppropriateDataFunctor(BSSubBehaviorGraphSingletonData &arData, BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> &arAutoQueue) : rData(arData), rAutoQueue(arAutoQueue), bQueuedSomething(false) {}

void QueuedSubBehaviorHandles::SetBSSubBehaviorGraphSingletonData(BSSubBehaviorGraphSingletonData &arBSSubBehaviorGraphSingletonData) {
    spBSSubBehaviorGraphSingletonData = &arBSSubBehaviorGraphSingletonData;
}

void QueuedSubBehaviorHandles::ClearBSSubBehaviorGraphSingletonData() {
    spBSSubBehaviorGraphSingletonData = 0;
}

}  // namespace
