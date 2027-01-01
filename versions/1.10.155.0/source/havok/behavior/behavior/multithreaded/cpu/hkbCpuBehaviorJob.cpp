#include "havok/behavior/behavior/multithreaded/cpu/hkbcpubehaviorjob.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

hkJobQueue::JobStatus hkbCpuBehaviorJob::processGenerateNodesJob(hkJobQueue &arJobQueue, hkJobQueue::JobQueueEntry &arJobQueueEntry) {
    return hkJobQueue::NO_JOBS_AVAILABLE;
}
