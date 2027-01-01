#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

void hkJobQueue::setQueueCapacityForCpuCache(int aiValue) {}

void hkJobQueue::setExternalProfiler(hkExternalJobProfiler *apExternalJobProfiler) {
    m_externalJobProfiler = apExternalJobProfiler;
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
