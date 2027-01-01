#pragma once
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

struct hkbBehaviorJobQueueUtils {
    static void registerWithJobQueue(hkJobQueue *);
    static hkJobQueue::JobPopFuncResult popBehaviorJob(hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntry &);
    static hkJobQueue::JobCreationStatus finishBehaviorJob(hkJobQueue &, hkJobQueue::DynamicData *, const hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntryInput &);
};
