#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubbehaviorgraphsingleton.h"
#include "bsanimation/bssubbehaviorgraphsingleton.local.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"

extern IOManager *pIOManager;

SharedBehaviorGraphData::SharedBehaviorGraphData() : pRootSubGraph(0) {
    spGlobalTransitionData = 0;
}

namespace {

QueuedSubBehaviorHandles::QueuedSubBehaviorHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) :
                                                   BShkbHkxDB::QueuedHandles(aePriority, apParent) {
    bWarnOnError = false;
}

void QueuedSubBehaviorHandles::DoOnCanceled() {
    spBSSubBehaviorGraphSingletonData = 0;
}

void QueuedSubBehaviorHandles::DoClearHandles() {}

}  // namespace

BSSubBehaviorGraphSingletonData::~BSSubBehaviorGraphSingletonData() {}

void BSSubBehaviorGraphSingletonData::CancelSingletonDataTask() {
    pIOManager->CancelTask(this, 0);
}

void BSSubBehaviorGraphSingletonData::Cancel(BS_TASK_STATE aeBS_TASK_STATE, void *apBuffer) {
    if (!bFinishedLoading)
        pIOManager->CancelTask(spSubBehaviorHandles, 0);
}

void BSSubBehaviorGraphSingletonData::Finish() {}

namespace {

const char *BSSubBehaviorGraphSingletonDataQueuePolicy::QName() {
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}

}  // namespace

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::Finish() {}

BSSubBehaviorGraphSingleton::BSSubBehaviorGraphSingleton() : SubBehaviorIDSetA(127) {
    for (unsigned char uc = 1; uc < 128; ++uc)
        SubBehaviorIDSetA.Add(uc);
}

BSSubBehaviorGraphSingleton::~BSSubBehaviorGraphSingleton() {}

namespace {

LoadAppropriateDataFunctor::LoadAppropriateDataFunctor(BSSubBehaviorGraphSingletonData &arData,
                                                       BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> &arAutoQueue) :
                                                       rData(arData), rAutoQueue(arAutoQueue), bQueuedSomething(false) {}

void QueuedSubBehaviorHandles::SetBSSubBehaviorGraphSingletonData(BSSubBehaviorGraphSingletonData &arBSSubBehaviorGraphSingletonData) {
    spBSSubBehaviorGraphSingletonData = &arBSSubBehaviorGraphSingletonData;
}

void QueuedSubBehaviorHandles::ClearBSSubBehaviorGraphSingletonData() {
    spBSSubBehaviorGraphSingletonData = 0;
}

}  // namespace
