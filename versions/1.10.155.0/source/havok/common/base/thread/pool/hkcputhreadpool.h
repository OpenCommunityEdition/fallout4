#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/thread/pool/hkthreadpool.h"
#include "havok/common/base/thread/semaphore/hksemaphore.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/common/base/thread/thread/hkthread.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkCpuThreadPool;
class hkJobQueue;
class hkMemoryAllocator;
class hkMemoryRouter;
struct hkContainerHeapAllocator;
struct hkCpuThreadPoolCinfo;
struct hkTimerData;
template <class T> class hkArrayBase;

struct hkCpuThreadPoolCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCpuThreadPoolCinfo);
    hkCpuThreadPoolCinfo();
    int m_numThreads;
    hkArray<int, hkContainerHeapAllocator> m_hardwareThreadIds;
    int m_stackSize;
    int m_timerBufferPerThreadAllocation;
    const char *m_threadName;
};

class hkCpuThreadPool : public hkThreadPool {
public:
    enum ThreadStartMode {
        START_THREADS_ON_CONSTRUCTION,
        START_THREADS_MANUALLY,
    };
    struct TaskQueueWorkLoad {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TaskQueueWorkLoad);
        hkTaskQueue *m_taskQueue;
        hkTaskQueue::WaitingMode m_waitingMode;
    };
    struct ThreadData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ThreadData);
        ThreadData();
        hkCpuThreadPool *m_threadPool;
        hkThread m_thread;
        int m_threadId;
        int m_hardwareThreadId;
        bool m_killThread;
        bool m_clearTimers;
        hkSemaphore m_semaphore;
        char *m_monitorStreamBegin;
        char *m_monitorStreamEnd;
    };
    typedef void (*WorkerFunction)(void *);
protected:
    virtual void threadMain(int);
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCpuThreadPool);
    hkCpuThreadPool(const hkCpuThreadPoolCinfo &, ThreadStartMode);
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
    static void *threadMainForwarder(void *);
    void threadProcessingLoop(int, hkMemoryRouter *);
    static void jobQueueWorkerFunction(void *);
    static void taskQueueWorkerFunction(void *);
    ThreadData m_workerThreads[12];
    void (*m_workerFunction)(void *);
    void *m_workLoad;
    TaskQueueWorkLoad m_taskQueueWorkLoad;
    hkSemaphore m_workerThreadFinished;
    int m_numThreads;
    int m_timerBufferAllocation;
    hkBool m_gcThreadMemoryOnCompletion;
    hkBool m_isRunning;
    const char *m_threadName;
    int m_stackSize;
};
