#include <string.h>
#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjobqueueutils.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

hkJobQueue::JobPopFuncResult hkbBehaviorJobQueueUtils::popBehaviorJob(hkJobQueue &queue, hkJobQueue::DynamicData *data,
    hkJobQueue::JobQueueEntry &jobIn, hkJobQueue::JobQueueEntry &jobOut) {
    memcpy(&jobOut, &jobIn, 256);
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobCreationStatus hkbBehaviorJobQueueUtils::finishBehaviorJob(hkJobQueue &arJobQueue, hkJobQueue::DynamicData *apDynamicData,
                                                                          const hkJobQueue::JobQueueEntry &arJobQueueEntry,
                                                                          hkJobQueue::JobQueueEntryInput &arJobQueueEntryInput) {
    return hkJobQueue::NO_JOB_CREATED;
}
