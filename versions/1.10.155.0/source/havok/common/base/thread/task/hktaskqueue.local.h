#pragma once
#include "havok/source/common/base/thread/task/hktaskqueue.h"

template <class T, int U, class V> struct hkHandle;

class hkTaskQueueEx : public hkTaskQueue {
public:
    void addAvailableTasksInGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, hkTaskQueue::LockMode);
};
