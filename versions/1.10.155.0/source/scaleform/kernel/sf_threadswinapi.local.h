#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_threads.h"

namespace Scaleform { class AcquireInterface; class Mutex; class Thread; class ThreadList; template <class T, class U> class HashsetCachedEntry; template <class T, int U> struct AllocatorGH; }

namespace Scaleform {

class Mutex_AreadyLockedAcquireInterface : public Scaleform::AcquireInterface {
public:
    virtual void AddRef();
    virtual void Release(unsigned int);
    Mutex_AreadyLockedAcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    Scaleform::Mutex * pMutex;  // 0x8
};

class MutexImpl : public Scaleform::NewOverrideBase<2> {
public:
    MutexImpl(Scaleform::Mutex *, bool);
    ~MutexImpl();
    void DoLock();
    bool TryLock();
    void Unlock(Scaleform::Mutex *);
    bool IsLockedByAnotherThread(Scaleform::Mutex *);
    bool IsSignaled() const;
    Scaleform::AcquireInterface * GetAcquireInterface(Scaleform::Mutex *);
private:
    void * hMutexOrSemaphore;  // 0x0
    bool Recursive;  // 0x8
    volatile unsigned int LockCount;  // 0xc
    Scaleform::Mutex_AreadyLockedAcquireInterface AreadyLockedAcquire;  // 0x10
};

class WaitConditionImpl : public Scaleform::NewOverrideBase<2> {
public:
    struct EventPoolEntry : public Scaleform::NewOverrideBase<2> {
        void * hEvent;  // 0x0
        Scaleform::WaitConditionImpl::EventPoolEntry * pNext;  // 0x8
        Scaleform::WaitConditionImpl::EventPoolEntry * pPrev;  // 0x10
    };
private:
    Scaleform::WaitConditionImpl::EventPoolEntry * GetNewEvent();
    void ReleaseEvent(Scaleform::WaitConditionImpl::EventPoolEntry *);
    void QueuePush(Scaleform::WaitConditionImpl::EventPoolEntry *);
    Scaleform::WaitConditionImpl::EventPoolEntry * QueuePop();
    void QueueFindAndRemove(Scaleform::WaitConditionImpl::EventPoolEntry *);
public:
    WaitConditionImpl();
    ~WaitConditionImpl();
    bool Wait(Scaleform::Mutex *, unsigned int);
    void Notify();
    void NotifyAll();
private:
    Scaleform::Lock WaitQueueLoc;  // 0x0
    Scaleform::WaitConditionImpl::EventPoolEntry * pFreeEventList;  // 0x28
    Scaleform::WaitConditionImpl::EventPoolEntry * pQueueHead;  // 0x30
    Scaleform::WaitConditionImpl::EventPoolEntry * pQueueTail;  // 0x38
};

class ThreadList : public Scaleform::NewOverrideBase<2> {
public:
    struct ThreadHashOp {
        unsigned __int64 operator()(const Scaleform::Thread *);
    };
private:
    void addThread(Scaleform::Thread *);
    void removeThread(Scaleform::Thread *);
    void finishAllThreads();
public:
    ThreadList();
    ~ThreadList();
    static void AddRunningThread(Scaleform::Thread *);
    static void RemoveRunningThread(Scaleform::Thread *);
    static void FinishAllThreads();
private:
    static Scaleform::ThreadList * volatile pRunningThreads;
    Scaleform::HashSet<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp> > ThreadSet;  // 0x0
    Scaleform::Mutex ThreadMutex;  // 0x8
    Scaleform::WaitCondition ThreadsEmpty;  // 0x30
    void * RootThreadId;  // 0x38
};

}  // namespace Scaleform
