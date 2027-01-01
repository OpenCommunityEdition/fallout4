#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkThreadPool();
};
