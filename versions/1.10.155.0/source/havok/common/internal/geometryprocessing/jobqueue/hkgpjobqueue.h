#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkCriticalSection;
class hkSemaphore;
class hkThread;
struct hkContainerHeapAllocator;

struct hkgpJobQueue {
    struct IJob {
        virtual ~IJob();
        virtual void run() const = 0;
        IJob(int);
        int m_id;  // 0x8
        int m_multiplicity;  // 0xc
        hkInplaceArray<int, 8, hkContainerHeapAllocator> m_dependencies;  // 0x10
    };
    template <class T>
    struct ReferenceWrapper {
        ReferenceWrapper(T &);
        T * operator->();
        T & m_ref;
    };
    template <class T>
    struct WrapType {
        typedef hkgpJobQueue::ReferenceWrapper<T> Wrapper;
    };
    template <class T>
    struct Box : public hkgpJobQueue::IJob {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Box(const T &, int);
        virtual void run() const;
        T m_job;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkgpJobQueue(int);
    ~hkgpJobQueue();
    void waitForCompletion();
    int getNumThreads() const;
private:
    void push(hkgpJobQueue::IJob *);
    void threadMain();
    static void * threadStart(void *);
    hkInplaceArray<hkThread *, 8, hkContainerHeapAllocator> m_threads;  // 0x0
    hkCriticalSection * m_jobsLock;  // 0x50
    hkSemaphore * m_newJobEvent;  // 0x58
    hkSemaphore * m_endJobEvent;  // 0x60
    hkSemaphore * m_endThreadEvent;  // 0x68
    hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator> m_jobs;  // 0x70
    hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator> m_jobsToDelete;  // 0x80
    hkArray<int, hkContainerHeapAllocator> m_pendingJobIds;  // 0x90
    int m_numPendings;  // 0xa0
};
