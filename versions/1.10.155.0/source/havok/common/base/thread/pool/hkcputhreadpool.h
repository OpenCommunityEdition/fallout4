#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/thread/thread/hkthread.h"

class hkCpuThreadPool;
class hkJobQueue;
class hkMemoryAllocator;
class hkMemoryRouter;
struct hkContainerHeapAllocator;
struct hkCpuThreadPoolCinfo;
struct hkTimerData;
template <class T> class hkArrayBase;

struct hkCpuThreadPoolCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCpuThreadPoolCinfo();
    int m_numThreads;  // 0x0
    hkArray<int, hkContainerHeapAllocator> m_hardwareThreadIds;  // 0x8
    int m_stackSize;  // 0x18
    int m_timerBufferPerThreadAllocation;  // 0x1c
    const char * m_threadName;  // 0x20
};

class hkCpuThreadPool : public hkThreadPool {
public:
    enum ThreadStartMode {
        START_THREADS_ON_CONSTRUCTION,
        START_THREADS_MANUALLY,
    };
    struct TaskQueueWorkLoad {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTaskQueue * m_taskQueue;  // 0x0
        hkTaskQueue::WaitingMode m_waitingMode;  // 0x8
    };
    struct ThreadData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ThreadData();
        hkCpuThreadPool * m_threadPool;  // 0x0
        hkThread m_thread;  // 0x8
        int m_threadId;  // 0x18
        int m_hardwareThreadId;  // 0x1c
        bool m_killThread;  // 0x20
        bool m_clearTimers;  // 0x21
        hkSemaphore m_semaphore;  // 0x28
        char * m_monitorStreamBegin;  // 0x30
        char * m_monitorStreamEnd;  // 0x38
    };
    typedef void (*WorkerFunction)(void *);
protected:
    virtual void threadMain(int);
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCpuThreadPool(const hkCpuThreadPoolCinfo &, hkCpuThreadPool::ThreadStartMode);
    virtual ~hkCpuThreadPool();
    void startThreads(const hkCpuThreadPoolCinfo &);
    void processWorkLoad(void (*)(void *), void *);
    virtual void processJobQueue(hkJobQueue *, hkJobType);
    virtual void processTaskQueue(hkTaskQueue *, hkTaskQueue::WaitingMode);
    virtual void waitForCompletion();
    virtual bool isProcessing() const;
    virtual void appendTimerData(hkArrayBase<hkTimerData> &, hkMemoryAllocator &);
    virtual void clearTimerData();
    virtual int getNumThreads() const;
    virtual void setNumThreads(int);
    virtual void gcThreadMemoryOnNextCompletion();
    static void setThreadAffinity(int);
protected:
    void addThread();
    void removeThread();
    static void * threadMainForwarder(void *);
    void threadProcessingLoop(int, hkMemoryRouter *);
    static void jobQueueWorkerFunction(void *);
    static void taskQueueWorkerFunction(void *);
    hkCpuThreadPool::ThreadData m_workerThreads[12];  // 0x10
    void (*m_workerFunction)(void *);  // 0x310
    void * m_workLoad;  // 0x318
    hkCpuThreadPool::TaskQueueWorkLoad m_taskQueueWorkLoad;  // 0x320
    hkSemaphore m_workerThreadFinished;  // 0x330
    int m_numThreads;  // 0x338
    int m_timerBufferAllocation;  // 0x33c
    hkBool m_gcThreadMemoryOnCompletion;  // 0x340
    hkBool m_isRunning;  // 0x341
    const char * m_threadName;  // 0x348
    int m_stackSize;  // 0x350
};
