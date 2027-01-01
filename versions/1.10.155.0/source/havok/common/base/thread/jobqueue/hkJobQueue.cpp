#include <windows.h>
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"

void hkJobQueue::setQueueCapacityForCpuCache(int aiValue) {}

void hkJobQueue::setExternalProfiler(hkExternalJobProfiler *apExternalJobProfiler) {
    m_externalJobProfiler = apExternalJobProfiler;
}

hkJobQueue::DynamicData *hkJobQueue::lockQueue(char *apString) {
    EnterCriticalSection(&m_criticalSection.m_section);
    return m_data;
}

void hkJobQueue::unlockQueue(hkJobQueue::DynamicData *apDynamicData) {
    LeaveCriticalSection(&m_criticalSection.m_section);
}

hkJobQueue::JobStatus hkJobQueue::getNextJob(hkJobQueue::JobQueueEntry &arJobQueueEntry, hkJobQueue::WaitStatus aeWaitStatus) {
    return finishJobAndGetNextJob(0, arJobQueueEntry, aeWaitStatus);
}

void hkJobQueue::checkQueueAndReleaseOneWaitingThread(int aiValue, hkJobQueue::DynamicData *apDynamicData) {
    if (aiValue < m_numQueueSemaphores && apDynamicData->m_numThreadsWaiting[aiValue] != 0) {
        --apDynamicData->m_numThreadsWaiting[aiValue];
        hkSemaphore::release(m_queueSemaphores[aiValue], 1);
    } else {
        releaseOneWaitingThread(apDynamicData);
    }
}

hkJobQueue::WaitPolicy hkJobQueue::getWaitPolicy() {
    return m_data->m_waitPolicy;
}

int hkJobQueue::getMasterThreadFinishingFlags() {
    return m_data->m_masterThreadFinishingFlags;
}

int hkJobQueue::getSemaphoreIndex(int aiValue) {
    return m_cpuThreadIndexToSemaphoreIndex[aiValue];
}

void hkJobQueue::setNumRunningSpus(int aiValue) {}

hkJobQueueHwSetup::SpuSchedulePolicy hkJobQueue::setSpuSchedulingPolicy(hkJobQueueHwSetup::SpuSchedulePolicy aeSpuSchedulePolicy) {
    return m_hwSetup.m_spuSchedulePolicy;
}
