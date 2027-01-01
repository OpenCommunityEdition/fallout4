#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class AcquireInterface; class DefaultAcquireInterface; class Mutex; class MutexImpl; class Semaphore; class Thread; class WaitConditionImpl; class Waitable; template <int T, int U, int V> struct ArrayConstPolicy; }

namespace Scaleform {

class AcquireInterface {
public:
    virtual ~AcquireInterface() {}
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    static bool AcquireMultipleObjects(Scaleform::Waitable **, unsigned int, unsigned int);
    static int AcquireOneOfMultipleObjects(Scaleform::Waitable **, unsigned int, unsigned int);
};

class DefaultAcquireInterface : public Scaleform::AcquireInterface {
public:
    virtual ~DefaultAcquireInterface() {}
    static Scaleform::DefaultAcquireInterface * GetDefaultAcquireInterface();
};

class Waitable : public Scaleform::RefCountBase<Scaleform::Waitable, 2> {
public:
    class HandlerStruct {
    public:
        HandlerStruct(const Scaleform::Waitable::HandlerStruct &arHandlerStruct) :
            Handler(arHandlerStruct.Handler),
            pUserData(arHandlerStruct.pUserData) {
        }
        HandlerStruct(void (*apValue)(void *), void *apBuffer) : Handler(apValue), pUserData(apBuffer) {}
        HandlerStruct() : Handler(0), pUserData(0) {}
        Scaleform::Waitable::HandlerStruct & operator=(const Scaleform::Waitable::HandlerStruct &);
        bool operator==(const Scaleform::Waitable::HandlerStruct &arHandlerStruct) {
            return Handler == arHandlerStruct.Handler && pUserData == arHandlerStruct.pUserData;
        }
        void (*Handler)(void *);  // 0x0
        void * pUserData;  // 0x8
    };
    struct HandlerArray : public Scaleform::NewOverrideBase<2> {
        typedef Scaleform::ArrayConstPolicy<0, 16, 1> SizePolicyType;
        typedef Scaleform::Array<Scaleform::Waitable::HandlerStruct, 2, Scaleform::ArrayConstPolicy<0, 16, 1> > HandlerArrayType;
        HandlerArray() { RefCount = 1; }
        void AddRef() { RefCount++; }
        void Release() {
            if (--RefCount == 0)
                delete this;
        }
        void CallWaitHandlers();
        Scaleform::AtomicInt<long> RefCount;  // 0x0
        Scaleform::Array<Scaleform::Waitable::HandlerStruct, 2, Scaleform::ArrayConstPolicy<0, 16, 1> > Handlers;  // 0x8
        Scaleform::Lock HandlersLock;  // 0x20
    };
    class CallableHandlers {
        friend class Waitable;

    public:
        CallableHandlers() { pArray = 0; }
        void CallWaitHandlers() {
            if (pArray)
                pArray->CallWaitHandlers();
        }
    private:
        Scaleform::Ptr<Scaleform::Waitable::HandlerArray> pArray;  // 0x0
    };
    typedef void (*WaitHandler)(void *);
    virtual bool IsSignaled() const;
    virtual Scaleform::AcquireInterface * GetAcquireInterface();
    Waitable(bool);
    virtual ~Waitable();
    void CallWaitHandlers();
    void GetCallableHandlers(CallableHandlers *phandlers) {
        if (pHandlers) {
            pHandlers->AddRef();
            phandlers->pArray = *pHandlers;
        }
    }
    bool AddWaitHandler(void (*)(void *), void *);
    bool RemoveWaitHandler(void (*)(void *), void *);
    bool Wait(unsigned int);
    bool Acquire(unsigned int);
protected:
    Scaleform::Waitable::HandlerArray * pHandlers;  // 0x10
};

class Mutex : public Scaleform::Waitable, public Scaleform::AcquireInterface {
public:
    class Locker {
    public:
        Locker(Mutex *pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Scaleform::Mutex * pMutex;  // 0x0
    };
    Mutex(bool recursive = true, bool multiWait = false);
    virtual ~Mutex();
    void DoLock();
    bool TryLock();
    void Unlock();
    bool IsLockedByAnotherThread();
    virtual bool IsSignaled() const;
    virtual Scaleform::AcquireInterface * GetAcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
private:
    Scaleform::MutexImpl * pImpl;  // 0x20
};

class WaitCondition {
public:
    WaitCondition();
    ~WaitCondition();
    bool Wait(Scaleform::Mutex *, unsigned int);
    void Notify();
    void NotifyAll();
private:
    Scaleform::WaitConditionImpl * pImpl;  // 0x0
};

class Event : public Scaleform::Waitable, public Scaleform::AcquireInterface {
public:
    Event(bool, bool);
    virtual ~Event();
    bool Wait(unsigned int);
    void SetEvent();
    void ResetEvent();
    void PulseEvent();
    virtual bool IsSignaled() const;
    virtual Scaleform::AcquireInterface * GetAcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
private:
    volatile bool State;  // 0x20
    volatile bool Temporary;  // 0x21
    Scaleform::Mutex StateMutex;  // 0x28
    Scaleform::WaitCondition StateWaitCondition;  // 0x50
};

class Semaphore : public Scaleform::Waitable, public Scaleform::AcquireInterface {
public:
    class Locker {
    public:
        Locker(Scaleform::Semaphore *, int);
        ~Locker() { pSemaphore->ReleaseSemaphore(Count); }
        Scaleform::Semaphore * pSemaphore;  // 0x0
        int Count;  // 0x8
    };
    Semaphore(int, bool);
    virtual ~Semaphore();
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const;
    bool ObtainSemaphore(int, unsigned int);
    bool ReleaseSemaphore(int);
    int operator++(int);
    int operator--(int);
    int operator+=(int);
    int operator-=(int);
    Scaleform::Waitable * CreateWaitableIncrement(int);
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    virtual bool IsSignaled() const;
    virtual Scaleform::AcquireInterface * GetAcquireInterface();
protected:
    int MaxValue;  // 0x20
    volatile int Value;  // 0x24
    Scaleform::Mutex ValueMutex;  // 0x28
    Scaleform::WaitCondition ValueWaitCondition;  // 0x50
};

class Thread : public Scaleform::Waitable, public Scaleform::AcquireInterface {
public:
    enum ThreadState {
        NotRunning,
        Running,
        Suspended,
    };
    enum ThreadPriority {
        CriticalPriority,
        HighestPriority,
        AboveNormalPriority,
        NormalPriority,
        BelowNormalPriority,
        LowestPriority,
        IdlePriority,
    };
    struct CreateParams {
        CreateParams(int (*apValue)(Scaleform::Thread *, void *), void *apBuffer, unsigned __int64 aiValue, int aiValue2, Scaleform::Thread::ThreadState aeThreadState, Scaleform::Thread::ThreadPriority aeThreadPriority) :
            threadFunction(apValue),
            userHandle(apBuffer),
            stackSize(aiValue),
            processor(aiValue2),
            initialState(aeThreadState),
            priority(aeThreadPriority) {
        }
        int (*threadFunction)(Scaleform::Thread *, void *);  // 0x0
        void * userHandle;  // 0x8
        unsigned __int64 stackSize;  // 0x10
        int processor;  // 0x18
        Scaleform::Thread::ThreadState initialState;  // 0x1c
        Scaleform::Thread::ThreadPriority priority;  // 0x20
    };
    typedef int (*ThreadFn)(Scaleform::Thread *, void *);
    virtual int Run();
    virtual void OnExit();
    virtual bool Start(Scaleform::Thread::ThreadState);
    virtual void Exit(int);
    virtual void SetThreadName(const char *);
protected:
    Thread(const Scaleform::Thread &);
public:
    Thread(const Scaleform::Thread::CreateParams &);
    Thread(int (*)(Scaleform::Thread *, void *), void *, unsigned __int64, int, Scaleform::Thread::ThreadState);
    Thread(unsigned __int64, int);
    virtual ~Thread();
    static void FinishAllThreads();
    bool Suspend();
    bool Resume();
    bool GetExitFlag() const;
    void SetExitFlag(bool);
    bool IsFinished() const;
    bool IsSuspended() const;
    Scaleform::Thread::ThreadState GetThreadState() const;
    static int GetCPUCount();
    int GetExitCode() const;
    void * GetOSHandle() const;
    void * GetThreadId() const;
    static int GetOSPriority(Scaleform::Thread::ThreadPriority);
    static bool Sleep(unsigned int);
    static bool MSleep(unsigned int);
    virtual bool IsSignaled() const { return (ThreadFlags.Value >> 1) & 1; }
    virtual Scaleform::AcquireInterface * GetAcquireInterface() {
        if (this)
            return this;
        return 0;
    }
    virtual bool CanAcquire() { return IsSignaled(); }
    virtual bool TryAcquire() { return IsSignaled(); }
protected:
    void CleanupSystemThread();
    int PRun();
    void FinishAndRelease();
    void Init(const Scaleform::Thread::CreateParams &);
public:
    int (*ThreadFunction)(Scaleform::Thread *, void *);  // 0x20
    void * UserHandle;  // 0x28
protected:
    Scaleform::AtomicInt<unsigned long> ThreadFlags;  // 0x30
    Scaleform::AtomicInt<long> SuspendCount;  // 0x34
    unsigned __int64 StackSize;  // 0x38
    int Processor;  // 0x40
    Scaleform::Thread::ThreadPriority Priority;  // 0x44
    void * ThreadHandle;  // 0x48
    void * volatile IdValue;  // 0x50
    int ExitCode;  // 0x58
};

}  // namespace Scaleform
