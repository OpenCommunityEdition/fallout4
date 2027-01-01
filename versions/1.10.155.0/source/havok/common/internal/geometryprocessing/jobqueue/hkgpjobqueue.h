#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkCriticalSection;
class hkSemaphore;
class hkThread;
struct hkContainerHeapAllocator;

struct hkgpJobQueue {
    struct IJob {
        IJob(int multiplicity) : m_id(-1), m_multiplicity(multiplicity) {}
        virtual ~IJob() {}
        virtual void run() const = 0;
        int m_id;
        int m_multiplicity;
        hkInplaceArray<int, 8, hkContainerHeapAllocator> m_dependencies;
    };
    template <class T>
    struct ReferenceWrapper {
        ReferenceWrapper(T &ref) : m_ref(ref) {}
        T *operator->() { return &m_ref; }
        T &m_ref;
    };
    template <class T>
    struct WrapType {
        typedef ReferenceWrapper<T> Wrapper;
    };
    template <class T>
    struct Box : public IJob {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Box);
        Box(const T &job, int multiplicity) : IJob(multiplicity), m_job(job) {}
        virtual void run() const { typename WrapType<T>::Wrapper(const_cast<T &>(m_job))->run(); }
        T m_job;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpJobQueue);
    hkgpJobQueue(int);
    ~hkgpJobQueue();

    template <class T>
    void appendJob(const T &job, int multiplicity) {
        push(new Box<T>(job, multiplicity));
    }

    void waitForCompletion();
    int getNumThreads() const;
private:
    void push(IJob *);
    void threadMain();
    static void *threadStart(void *);
    hkInplaceArray<hkThread *, 8, hkContainerHeapAllocator> m_threads;
    hkCriticalSection *m_jobsLock;
    hkSemaphore *m_newJobEvent;
    hkSemaphore *m_endJobEvent;
    hkSemaphore *m_endThreadEvent;
    hkArray<IJob *, hkContainerHeapAllocator> m_jobs;
    hkArray<IJob *, hkContainerHeapAllocator> m_jobsToDelete;
    hkArray<int, hkContainerHeapAllocator> m_pendingJobIds;
    int m_numPendings;
};
