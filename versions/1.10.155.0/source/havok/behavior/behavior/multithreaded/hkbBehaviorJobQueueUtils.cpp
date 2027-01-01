#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjobqueueutils.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

hkJobQueue::JobCreationStatus hkbBehaviorJobQueueUtils::finishBehaviorJob(hkJobQueue &arJobQueue, hkJobQueue::DynamicData *apDynamicData,
                                                                          const hkJobQueue::JobQueueEntry &arJobQueueEntry,
                                                                          hkJobQueue::JobQueueEntryInput &arJobQueueEntryInput) {
    return hkJobQueue::NO_JOB_CREATED;
}
