#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/thread/task/hktaskqueue.h"

class hkJobQueue;
class hkMemoryAllocator;
struct hkTimerData;
template <class T> class hkArrayBase;

class hkThreadPool : public hkReferencedObject {
public:
    virtual void processJobQueue(hkJobQueue *, hkJobType) = 0;
    virtual void processTaskQueue(hkTaskQueue *, hkTaskQueue::WaitingMode) = 0;
    virtual bool isProcessing() const = 0;
    virtual void waitForCompletion() = 0;
    virtual int getNumThreads() const = 0;
    virtual void setNumThreads(int) = 0;
    virtual void appendTimerData(hkArrayBase<hkTimerData> &, hkMemoryAllocator &) = 0;
    virtual void clearTimerData() = 0;
    virtual void gcThreadMemoryOnNextCompletion() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkThreadPool);
    virtual ~hkThreadPool() {}
};
