#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/thread/task/hktaskscheduler.h"
#include "havok/source/common/base/types/hkhandle.h"

void hkTaskQueue::activateTask(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId, hkHandle<unsigned short, 65535,
    hkTaskGraph::TaskIdDiscriminant> taskId, hkTask *task) {
    m_queueLock.enter();
    m_graphInfos[graphId].m_scheduler.activateTask(taskId, task);
    m_queueLock.leave();
}

void hkTaskQueue::processTasks(hkTaskQueue::WaitingMode waitingMode) {
    PrioritizedTask taskId;
    GetNextTaskResult eValue = finishTaskAndGetNext(&taskId, waitingMode, 0);
    while (!eValue) {
        getTask(taskId)->process();
        eValue = finishTaskAndGetNext(&taskId, waitingMode, &taskId);
    }
}
