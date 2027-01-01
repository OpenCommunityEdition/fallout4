#pragma once
#include "havok/common/base/thread/task/hktaskqueue.h"

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT> struct hkHandle;

class hkTaskQueueEx : public hkTaskQueue {
public:
    void addAvailableTasksInGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, hkTaskQueue::LockMode);
};
