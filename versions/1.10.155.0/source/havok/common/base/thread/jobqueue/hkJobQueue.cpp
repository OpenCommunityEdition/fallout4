#include <windows.h>
#include "havok/common/base/system/hardware/hkhardwareinfo.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkThreadLocalData<int> hkThreadNumber;

hkJobQueueHwSetup::hkJobQueueHwSetup() {
    m_cellRules = PPU_CANNOT_TAKE_SPU_TASKS;
    m_numCpuThreads = hkHardwareInfo::getNumHardwareThreads();
    m_spuSchedulePolicy = SEMAPHORE_WAIT_OR_SWITCH_ELF;
    m_noSpu = true;
}

void hkJobQueue::setQueueCapacityForJobType(hkJobType type, int queueCapacity) {
    char aBuffer[544];
    DynamicData *data = lockQueue(aBuffer);
    data->m_jobQueue[m_cpuTypesQueuesBegin + type].setCapacity(queueCapacity);
    for (int i = 0; i < m_numCustomJobs; ++i)
        data->m_jobQueue[m_customJobs[i].m_queueId].setCapacity(queueCapacity);
    for (int j = m_cpuCacheQueuesBegin; j < m_cpuCustomQueuesBegin; ++j)
        data->m_jobQueue[j].setCapacity(queueCapacity);
    unlockQueue(data);
}

void hkJobQueue::setQueueCapacityForCpuCache(int aiValue) {}

void hkJobQueue::setExternalProfiler(hkExternalJobProfiler *apExternalJobProfiler) {
    m_externalJobProfiler = apExternalJobProfiler;
}

int hkJobQueue::getQueueIndexForJob(const hkJob &key) {
    __int64 count = m_numCustomJobs;
    int index = 0;
    __int64 i = 0;
    if (count > 0) {
        unsigned char *entry = &m_customJobs[0].m_jobSubType;
        unsigned char uiValue = key.m_jobType.val();
        do {
            if (uiValue == entry[-4] && key.m_jobSubType == *entry)
                return m_customJobs[index].m_queueId;
            ++i;
            ++index;
            entry += 8;
        } while (i < count);
    }
    return key.m_jobType.val() + m_cpuTypesQueuesBegin;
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

void hkJobQueue::addJob(hkJobQueue::JobQueueEntry &apArg2, hkJobQueue::JobPriority apArg3) {
    char aBuffer[544];
    DynamicData *pDynamicData = lockQueue(aBuffer);
    addJobQueueLocked(pDynamicData, apArg2, apArg3);
    unlockQueue(pDynamicData);
}

void hkJobQueue::setWaitPolicy(hkJobQueue::WaitPolicy apArg2) {
    char aBuffer[544];
    DynamicData *pDynamicData = lockQueue(aBuffer);
    m_data->m_waitPolicy = apArg2;
    if (!apArg2)
        releaseWaitingThreads(pDynamicData);
    unlockQueue(pDynamicData);
}

hkJobQueue::WaitPolicy hkJobQueue::getWaitPolicy() {
    return m_data->m_waitPolicy;
}

int hkJobQueue::getMasterThreadFinishingFlags() {
    return m_data->m_masterThreadFinishingFlags;
}

void hkJobQueue::setMasterThreadFinishingFlags(int flags) {
    char aBuffer[544];
    DynamicData *data = lockQueue(aBuffer);
    m_data->m_masterThreadFinishingFlags = flags;
    if (data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]]) {
        --data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]];
        hkSemaphore::release(m_queueSemaphores[m_cpuThreadIndexToSemaphoreIndex[0]], 1);
    }
    unlockQueue(data);
}

int hkJobQueue::getSemaphoreIndex(int aiValue) {
    return m_cpuThreadIndexToSemaphoreIndex[aiValue];
}

void hkJobQueue::registerJobHandler(hkJobType index, hkJobQueue::hkJobHandlerFuncs source) {
    m_jobFuncs[index] = source;
}

void hkJobQueue::releaseWaitingThreads(hkJobQueue::DynamicData *data) {
    int index = 0;
    if (m_numQueueSemaphores <= 0)
        return;
    unsigned short *counts = data->m_numThreadsWaiting;
    hkSemaphore **semaphores = m_queueSemaphores;
    do {
        int count = *counts;
        *counts = 0;
        while (count > 0) {
            hkSemaphore::release(*semaphores, 1);
            --count;
        }
        ++index;
        ++counts;
        ++semaphores;
    } while (index < m_numQueueSemaphores);
}

void hkJobQueue::setNumRunningSpus(int aiValue) {}

hkJobQueueHwSetup::SpuSchedulePolicy hkJobQueue::setSpuSchedulingPolicy(hkJobQueueHwSetup::SpuSchedulePolicy aeSpuSchedulePolicy) {
    return m_hwSetup.m_spuSchedulePolicy;
}
