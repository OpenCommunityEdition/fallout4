#include "havok/behavior/behavior/multithreaded/cpu/hkbcpubehaviorjob.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjob.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

void addAttributesToJob(hkbGenerateNodesJob &arHkbGenerateNodesJob, const hkbBehaviorGraph &arHkbBehaviorGraph) {
    int iNumAttributes = arHkbBehaviorGraph.getNumAttributes();
    if (iNumAttributes != 0 && !arHkbGenerateNodesJob.m_attributes) {
        arHkbGenerateNodesJob.m_numAttributes = static_cast<unsigned short>(iNumAttributes);
        arHkbGenerateNodesJob.m_attributes = &arHkbBehaviorGraph.getData()->m_attributeDefaults[0];
    }
}

hkJobQueue::JobStatus hkbCpuBehaviorJob::processGenerateNodesJob(hkJobQueue &arJobQueue, hkJobQueue::JobQueueEntry &arJobQueueEntry) {
    return hkJobQueue::NO_JOBS_AVAILABLE;
}
