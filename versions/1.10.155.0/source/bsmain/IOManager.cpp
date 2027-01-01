#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include <Windows.h>
#include "Setting.h"

// @f4 0x141ca21a0
// BSTaskThread::BSTaskThread   iomanager.cpp:62
namespace f4m_141ca21b0 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern const void* DAT_142e2e338[];

struct BSThread {
    const void* const* vtable;  // 0x00
    uint8_t unk08[0x78];

    BSThread() { BSThread_ctor(); }
    BSThread* BSThread_ctor();
};

// src: RTTI (BSTaskThread vtable, base BSThread)
struct BSTaskThread : BSThread {
    void* unk80;                // 0x80
    void* event;                // 0x88
    bool stopRequested;         // 0x90

    BSTaskThread();
};

BSTaskThread::BSTaskThread()
{
    vtable = DAT_142e2e338;
    void** pending = &unk80;
    *pending = 0;
    event = CreateEventA(0, 0, 0, 0);
    bool* stop = &stopRequested;
    *stop = false;
}
}   // namespace f4m_141ca21b0

// @f4 0x141ca21f0
// BSTaskThread::~BSTaskThread   iomanager.cpp:66
namespace f4m_141ca2200 {
void BSThread_dtor(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        BSThread_dtor(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void BSTaskThread_dtor(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace f4m_141ca2200

// @f4 0x141ca2230
// BSTaskThread::SignalTask   iomanager.cpp:70
namespace f4m_141ca2240 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct Thread_141ca2240 {
    char unk00[0x40];
    unsigned long threadId;  // 40
    char unk44[0x44];
    void* event;             // 88
};

// src: Windows imports (GetCurrentThreadId, SetEvent); wakes the thread unless called from it. Name unknown.
void BSTaskThread_SignalTask(Thread_141ca2240* thread)
{
    if (GetCurrentThreadId() != thread->threadId) {
        SetEvent(thread->event);
    }
}
}   // namespace f4m_141ca2240

// @f4 0x141ca2270
// BSTaskThread::Pause   iomanager.cpp:94
namespace f4m_141ca2280 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off for a contended interlocked update: yield first, then sleep.
struct SpinWait
{
    uint32_t count;

    SpinWait() : count(0) {}

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
struct BSTAtomicValue;

template <>
struct BSTAtomicValue<unsigned __int64>
{
    volatile long long value;

    long long CompareSwap(long long desired, long long expected)
    {
        return _InterlockedCompareExchange64(&value, desired, expected);
    }
};

class BSTaskThread
{
public:
    bool Pause();

    char pad00[0x80];                                    // 00 - BSThread
    BSTAtomicValue<unsigned __int64> PauseResumeRequest; // 80
};

// Low dword counts pause requests, high dword counts resumes; both wrap.
inline uint64_t Outstanding(uint32_t pauses, uint32_t resumes)
{
    return pauses > resumes ? (uint64_t)(pauses - resumes) : (uint64_t)pauses - resumes + 0x100000000ULL;
}

// src: PC_PDB_2019 0x141ca2280
bool BSTaskThread::Pause()
{
    SpinWait spin; // Q14: declared before the first read
    long long oldValue = PauseResumeRequest.value;
    uint32_t pauses = (uint32_t)oldValue + 1;
    uint32_t resumes = (uint32_t)((uint64_t)oldValue >> 32);
    long long current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    while (current != oldValue) {
        oldValue = current;
        pauses = (uint32_t)oldValue + 1;
        resumes = (uint32_t)((uint64_t)oldValue >> 32);
        spin.Wait();
        current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    }
    return Outstanding(pauses, resumes) > 1;
}
}   // namespace f4m_141ca2280

// @f4 0x141ca2370
// BSTaskThread::Resume   iomanager.cpp:117
namespace f4m_141ca2380 {
// src: PC_PDB_2019 0x141ca2380
typedef struct {
    char m_pad00[0x40];
    unsigned int m_ownerThread;      // 0x40
    char m_pad44[0x3c];
    volatile long long m_request;    // 0x80  (PauseResumeRequest) - atomic counter
    HANDLE m_taskEvent;              // 0x88  (TaskEvent)
    char m_pad90[0x30];
    bool Resume();
} BSTaskThread;

typedef struct { unsigned int n; } RetryCount;

bool BSTaskThread::Resume() {
    unsigned __int64 oldValue = (unsigned __int64)m_request;
    RetryCount retries = { 0 };
    unsigned int high = (unsigned int)(oldValue >> 32);
    unsigned int low = (unsigned int)oldValue;
    unsigned int newHigh = high + 1;
    unsigned __int64 desired = ((unsigned __int64)newHigh << 32) | low;
    unsigned __int64 actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
    if (actual != oldValue) {
        do {
            oldValue = actual;
            high = (unsigned int)(oldValue >> 32);
            low = (unsigned int)oldValue;
            newHigh = high + 1;
            if (retries.n < 10000) { ++retries.n; Sleep(0); } else { Sleep(1); }
            desired = ((unsigned __int64)newHigh << 32) | low;
            actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
        } while (actual != oldValue);
    }
    bool result = (newHigh == low);
    if (result) {
        if (GetCurrentThreadId() != m_ownerThread)
            SetEvent(m_taskEvent);
    }
    return result;
}
}   // namespace f4m_141ca2380

// @f4 0x141ca2450
// BSTaskThread::WaitTask   iomanager.cpp:89
namespace f4m_141ca2460 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread_141ca2460 {
    char unk00[0x88];
    void* handle;  // 88
};

// src: Windows import (WaitForSingleObjectEx); waits on the thread handle, not alertable. Name unknown.
unsigned long BSTaskThread_WaitTask(const Thread_141ca2460* thread, unsigned long milliseconds)
{
    return WaitForSingleObjectEx(thread->handle, milliseconds, 0);
}
}   // namespace f4m_141ca2460

// @f4 0x141ca2470
// IOManager::ProcessQueue::ProcessQueue   iomanager.cpp:508
namespace f4m_141ca2480 {
class IOTask;
namespace BSTLocklessQueue {
template<class T,unsigned int Count,unsigned int Allocator>class PtrMultiProdCons {
public:
    T* QueueA[Count];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    PtrMultiProdCons() {
        memset(QueueA,0,sizeof(QueueA));
        uiQueueStart=0;uiQueueEnd=0;uiQueueFetched=0;uiQueueAlloced=0;
    }
};
}
class BSNonReentrantSpinLock {public:unsigned int uiLock;BSNonReentrantSpinLock():uiLock(0){}};
namespace IOManager {
class ProcessQueue {
public:
    BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void* pMemoryRoot;IOTask** TaskA;unsigned int* LinkA;BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize,uiTableAlloc;volatile unsigned int uiCount;
    ProcessQueue();
};
// src: PC_PDB_2019 0x141ca2480
ProcessQueue::ProcessQueue():pMemoryRoot(0),TaskA(0),LinkA(0),uiTableSize(0),uiTableAlloc(0),uiCount(0) {
    for(unsigned int i=0;i<7;++i){IndexQueueA[i][0]=~0u;IndexQueueA[i][1]=~0u;}
}
}
}   // namespace f4m_141ca2480

// @f4 0x141ca25d0
// IOManager::ProcessQueue::~ProcessQueue   iomanager.cpp:516
namespace f4m_141ca25e0 {
extern "C" void IOManager_ProcessQueue_RemoveAll(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141ca25e0 {
    uint8_t unk00[0x1238];
    void* ptr1238;
};

extern "C" void IOManager_ProcessQueue_dtor(Cls_141ca25e0* self)
{
    IOManager_ProcessQueue_RemoveAll(self);
    void* p = self->ptr1238;
    if (p != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
}
}   // namespace f4m_141ca25e0

// @f4 0x141ca2630
// IOManager::ProcessQueue::Push   iomanager.cpp:639
namespace f4m_141ca2640 {
extern "C" bool BSTLocklessQueue_PtrMultiProdCons_TryAdd(void* self, void* arg);
extern "C" void IOManager_ProcessQueue_ConsumeAdds(void* self);

struct RefCounted_141ca2640 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Owner_141ca2640 {
    uint8_t unk00[0x125C];
    volatile long counter;
};

extern "C" void IOManager_ProcessQueue_Push(Owner_141ca2640* self, RefCounted_141ca2640* arg)
{
    _InterlockedIncrement(&arg->refCount);
    _InterlockedIncrement(&self->counter);
    if (!BSTLocklessQueue_PtrMultiProdCons_TryAdd(self, arg)) {
        do {
            IOManager_ProcessQueue_ConsumeAdds(self);
        } while (!BSTLocklessQueue_PtrMultiProdCons_TryAdd(self, arg));
    }
}
}   // namespace f4m_141ca2640

// @f4 0x141ca2680
// IOManager::ProcessQueue::Pop   iomanager.cpp:652
namespace f4m_141ca2690 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca2690 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

// src: PDB 1.10.155 (class, member, Lock and Unlock with their bodies equal to the game's copies)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }

    unsigned int uiLock;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        void Pop(NiPointer<IOTask>& aspTask);

private:
        void ConsumeAdds();

        unsigned int PopIndexQueue(unsigned int auiQueueIndex)
        {
            unsigned int uiIndex = IndexQueueA[auiQueueIndex][0];
            if (uiIndex != 0xffffffff)
            {
                unsigned int uiNext = LinkA[uiIndex];
                if (uiNext == 0xffffffff)
                {
                    IndexQueueA[auiQueueIndex][1] = uiNext;
                }
                IndexQueueA[auiQueueIndex][0] = uiNext;
            }
            return uiIndex;
        }

        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex)
        {
            unsigned int uiTail = IndexQueueA[auiQueueIndex][1];
            if (uiTail == 0xffffffff)
            {
                IndexQueueA[auiQueueIndex][0] = auiIndex;
            }
            else
            {
                LinkA[uiTail] = auiIndex;
            }
            IndexQueueA[auiQueueIndex][1] = auiIndex;
            LinkA[auiIndex] = 0xffffffff;
        }

public:

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC = 6;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};




// src: PDB 1.10.155 0x141ca2690
void IOManager::ProcessQueue::Pop(NiPointer<IOTask>& aspTask)
{
    IOTask* pTask = 0;
    ConsumeAdds();
    for (unsigned int uiQueue = 0; uiQueue < 6 && !pTask; ++uiQueue)
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(Lock);
        unsigned int uiIndex = PopIndexQueue(uiQueue);
        if (uiIndex != 0xffffffff)
        {
            PushIndexQueue(uiAvailQueueIndexC, uiIndex);
            pTask = TaskA[uiIndex];
            TaskA[uiIndex] = 0;
        }
    }
    if (pTask)
    {
        aspTask = pTask;
        pTask->DecRefCount();
        _InterlockedDecrement((long*)&uiCount);
    }
    else
    {
        aspTask = 0;
    }
}
}   // namespace f4m_141ca2690

// @f4 0x141ca2f50
// IOManager::~IOManager   iomanager.cpp:778
namespace f4m_141ca2f60 {
class IOManager;
class MemoryManager;
void IOManager_dtor(uint8_t *self);
class IOManager {
public:
    class ProcessQueue;
    class ProcessQueue {
    public:
        void RemoveAll();
    };
public:
    void Shutdown();
};
class MemoryManager {
    friend void IOManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142e2e350;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern int DAT_145fff084;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);

void BSTEventSource_dtor(uint8_t *);
void BSTEventSource_dtor_2(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t *);

void IOManager_dtor(uint8_t *self)
{
    uint64_t *v1;
    struct { uint8_t *v; } w_v2;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142e2e350);
    if (DAT_145fff084 == 0) {
        ((IOManager *)(self))->Shutdown();
    }
    v1 = *(uint64_t **)(self + 0x13c0);
    if (v1 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v1)(v1,1);
    }
    w_v2.v = *(uint8_t **)(self + 0x13c8);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v2.v), false);
    DeleteCriticalSection((uint8_t *)(self + 0x1398));
    if (*(int64_t *)(self + 0x1380) != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x1380));
        *(uint32_t *)(self + 0x1390) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x1390));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x1380));
    ((IOManager::ProcessQueue *)((uint8_t *)(self + 0x100)))->RemoveAll();
    w_v2.v = *(uint8_t **)(self + 0x1338);
    if (w_v2.v != (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v2.v), false);
    }
    BSTEventSource_dtor ((uint8_t *)(self + 0x60));
    BSTEventSource_dtor_2((uint8_t *)(self + 8));
    return;
}
}   // namespace f4m_141ca2f60

// @f4 0x141ca31b0
// IOManager::RemoveTask   iomanager.cpp:978
namespace f4m_141ca31c0 {
struct Item_141ca31c0
{
    uint64_t pad00;
    uint64_t key;               // 0x08
};

struct Pool_141ca31c0
{
    bool IOManager_RemoveTask(Item_141ca31c0* item);

    char pad00[0x13c8];
    long* counts;               // 0x13c8
    char pad13d0[0x142c - 0x13d0];
    long total;                 // 0x142c
    long total2;                // 0x1430
};

bool IOManager_UnscheduleTask(Pool_141ca31c0* pool, Item_141ca31c0* item);

bool Pool_141ca31c0::IOManager_RemoveTask(Item_141ca31c0* item)
{
    bool removed = IOManager_UnscheduleTask(this, item);
    if (removed)
    {
        uint64_t key = item->key;
        uint32_t high = (uint32_t)(key >> 0x38);
        uint32_t low = (uint8_t)(key >> 0x30);
        uint32_t index = high * 5 + low;
        _InterlockedDecrement(&counts[index]);
        _InterlockedDecrement(&total);
        _InterlockedDecrement(&total2);
    }
    return removed;
}
}   // namespace f4m_141ca31c0

// @f4 0x141ca3210
// IOManager::AddTask   iomanager.cpp:932
namespace f4m_141ca3220 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

typedef volatile long InterlockedWord;
extern InterlockedWord IOTask_iStaticCounter;

enum IO_TASK_PRIORITY {
    kImmediatePriority = 0,
    kNoLoadingPriority = 6
};

enum BS_TASK_STATE {
    kTaskQueued = 1,
    kTaskScheduling = 2,
    kTaskCancelled = 6
};

class IOTask {
    friend class IOManager;

public:
    virtual ~IOTask();
    virtual bool GetName(char* name, unsigned int length);
    virtual void OnTaskFinished();
    virtual void Run() = 0;
    virtual void OnTaskCancelled();
    virtual bool HasPostProcess();
    virtual void PostProcess();
    virtual bool SetPriority(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

private:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint8_t order[4];
            uint8_t category;
            uint8_t priority;
        } keyParts;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;

    const bool bPausable;

    BS_TASK_STATE ReadStateForUpdate() const volatile { return eState; }
};

class IOManagerThread {
public:
    unsigned char threadState[0x40];
    unsigned long iThreadID;
    unsigned char threadHandles[0x44];
    void* hWakeEvent;
};

class IOManager {
public:
    bool AddTask(IOTask* apTask);

private:
    bool ScheduleTask(IOTask* apTask);

    unsigned char managerState[0x13c0];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    unsigned char schedulingState[0x54];
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
};

// src: PC_PDB_2019 0x141ca3220
bool IOManager::AddTask(IOTask* apTask)
{
    if (eLoadingQueuedPriority != kNoLoadingPriority &&
        apTask->keyParts.priority <= eLoadingQueuedPriority) {
        apTask->keyParts.priority = kImmediatePriority;
    }
    apTask->GenerateKey();

    while (apTask->eState != kTaskCancelled) {
        const BS_TASK_STATE previousState = apTask->ReadStateForUpdate();
        if (previousState != kTaskCancelled &&
            _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&apTask->eState),
                                        kTaskScheduling, previousState) == previousState) {
            if (ScheduleTask(apTask)) {
                const uint64_t key = apTask->iKey;
                const unsigned int bucket = 5 * static_cast<unsigned int>(key >> 56) +
                                            static_cast<uint8_t>(key >> 48);
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&pBucketCounts[bucket]));
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&uiBucketCountTotal));
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&uiQueuedCount));
                apTask->eState = kTaskQueued;

                IOManagerThread* thread = pThread;
                if (GetCurrentThreadId() != thread->iThreadID) {
                    SetEvent(thread->hWakeEvent);
                }
                break;
            }
            apTask->eState = previousState;
        }

        const uint16_t sequence = static_cast<uint16_t>(_InterlockedIncrement(&IOTask_iStaticCounter));
        apTask->iKey = (apTask->iKey & ~uint64_t(0xffff)) + sequence;
    }
    return true;
}
}   // namespace f4m_141ca3220

// @f4 0x141ca3330
// IOManager::RequeueTask   iomanager.cpp:995
namespace f4m_141ca3340 {
enum IO_TASK_PRIORITY
{
    kPriorityLow = 0,
    kPriorityNormal = 1,
    kPriorityHigh = 2,
};

class IOTask
{
public:
    void* vtbl;                       // 0x00
    unsigned __int64 iKey;            // 0x08
    char pad10[0x34 - 0x10];
    volatile long eState;             // 0x34
};

class IOManager
{
public:
    bool RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority);
    bool RemoveTask(IOTask* apTask);
    bool AddTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3340
bool IOManager::RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority)
{
    long eState = apTask->eState;
    bool result = false;

    if (eState == 0)
    {
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        result = true;
    }
    else if (eState <= 1 && _InterlockedCompareExchange(&apTask->eState, 2, eState) == eState)
    {
        RemoveTask(apTask);
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        if (_InterlockedCompareExchange(&apTask->eState, 0, 2) == 2)
            AddTask(apTask);
        result = true;
    }
    return result;
}
}   // namespace f4m_141ca3340

// @f4 0x141ca3700
// IOManager::WaitForTask   iomanager.cpp:1187
namespace f4m_141ca3710 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

enum BSTaskManagerWaitAction
{
    BSTASKMANAGER_WAIT_ACTION_WAITING = 1
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_NONE = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVED = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_COMPLETED = 5
};

template <class T>
class BSTEventSource
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50;
    void Notify(const T& arEvent);
};

class IOTask
{
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
};

class IOManager : public BSTEventSource<BSTaskManagerWaitAction>
{
public:
    virtual ~IOManager();
    void WaitForTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3710
void IOManager::WaitForTask(IOTask* apTask)
{
    unsigned int uiSpins = 0;
    while (apTask->eState == BS_TASK_STATE_RUNNING || apTask->eState == BS_TASK_STATE_FINISHING) {
        BSTaskManagerWaitAction eAction = BSTASKMANAGER_WAIT_ACTION_WAITING;
        Notify(eAction);
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}
}   // namespace f4m_141ca3710

// @f4 0x141ca3780
// IOManager::ForceSignal   iomanager.cpp:1660
namespace f4m_141ca3790 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct FUN_141ca3790_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct FUN_141ca3790_Outer {
    uint8_t unk00[0x13c0];
    FUN_141ca3790_Struct* unk13c0;
};

extern "C" void IOManager_ForceSignal(FUN_141ca3790_Outer* self)
{
    FUN_141ca3790_Struct* p = self->unk13c0;
    if (GetCurrentThreadId() != p->unk40) {
        SetEvent(p->unk88);
    }
}
}   // namespace f4m_141ca3790

// @f4 0x141ca39a0
// IOManager::AddPostProcessTask   iomanager.cpp:1262
namespace f4m_141ca39b0 {
// A job: counted by reference (the count at +0x30).
struct Job
{
	void* vtable;           // 00
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	volatile long refCount; // 30
};

// A bounded queue of 512 job slots; its counters each sit on their own cache line.
struct JobQueue
{
	Job* slots[512];                                   // 0000
	__declspec(align(128)) volatile long unk1000;      // 1000
	__declspec(align(128)) volatile long tail;         // 1080
	__declspec(align(128)) volatile long head;         // 1100
	__declspec(align(128)) volatile long reserved;     // 1180
	__declspec(align(128)) void* unk1200;              // 1200
	void* unk1208;
	void* unk1210;
	void* unk1218;
	void* unk1220;
	void* unk1228;
	uint32_t unk1230;                                  // 1230
	uint32_t unk1234;
	void* unk1238;
	void* unk1240;
	uint32_t* unk1248;                                 // 1248
	volatile long lock;                                // 1250
	uint32_t unk1254;
	uint32_t unk1258;
	volatile long pending;                             // 125C

	bool BSTLocklessQueue_PtrMultiProdCons_TryAdd(Job* a_job);
	void IOManager_ProcessQueue_ConsumeAdds();
};

// The owner of the queue (at +0x100).
struct JobManager
{
	void* vtable;                                      // 00
	__declspec(align(128)) uint32_t unk80;             // 80
	JobQueue queue;                                    // 100

	void IOManager_AddPostProcessTask(Job* a_job);
};

// Queues a job: takes a reference on it, counts it as pending, then offers it to the queue until it is taken,
// letting the queue do work between attempts.
void JobManager::IOManager_AddPostProcessTask(Job* a_job)
{
	JobQueue& jobs = queue;
	_InterlockedIncrement(&a_job->refCount);
	_InterlockedIncrement(&jobs.pending);
	while (!jobs.BSTLocklessQueue_PtrMultiProdCons_TryAdd(a_job))
		jobs.IOManager_ProcessQueue_ConsumeAdds();
}
}   // namespace f4m_141ca39b0

// @f4 0x141ca3a00
// IOManager::LoadQueuedPriority   iomanager.cpp:1302
namespace f4m_141ca3a10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern bool BSTaskThread_sDoUpdateSleep;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager {
public:
    static MemoryManager *GetSingleton() {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
    }
};
extern void MemoryManager_CleanCompactingStore(MemoryManager *self, bool abAlwaysCompact);
extern void MemoryManager_CleanPools(MemoryManager *self);
class BSSystemUtility {
public:
    char state[0xbd];
    bool bQuitRequested;
};
extern BSSystemUtility &BSSystemUtility_QInstance();
struct IOManagerThread {
    char threadState[64];
    unsigned threadID;
    char eventState[0x44];
    void *workEvent;
};
enum IO_TASK_PRIORITY { IO_PRIORITY_HIGH, IO_PRIORITY_NONE = 6, IO_PRIORITY_DISABLED };
enum BSTaskManagerWaitAction { WAIT_BEGIN, WAIT_UPDATE };
extern void BSTEventSource_Notify(void *self, const BSTaskManagerWaitAction &arEvent);
class IOManager;
extern void IOManager_RequeuePrioritiesToNewPriority(IOManager *self, IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
extern bool IOManager_UpdateQueue(IOManager *self);
struct IOProcessQueue {
    char queueState[0x125c];
    volatile unsigned count;
    char tail[0x20];
};
class IOManager {
    char managerBase[8];
    char waitEventSource[88];
    char taskCycleSource[160];
    IOProcessQueue PostProcessQueue;
    char resourcesAndLock[64];
    IOManagerThread *pThread;
    volatile int *pBucketCounts;
    void *pSchedRoot, *pSchedLowest, *pSystemTasks;
    unsigned (*pGetExternalCountCallback)();
    void (*pUpdateQueueCallback)(), (*pUpdateSecondaryQueueCallback)();
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(), (*pPauseCallback)(), (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile unsigned uiBucketCountTotal, uiQueuedCount;
    unsigned GetBucketCount(IO_TASK_PRIORITY priority) const {
        unsigned count = 0;
        for (unsigned i = 0; i <= static_cast<unsigned>(priority) * 5 + 4; ++i)
            count += pBucketCounts[i];
        return count;
    }
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x141ca3a10
void IOManager::LoadQueuedPriority(IO_TASK_PRIORITY aePriority) {
    if (eLoadingQueuedPriority == IO_PRIORITY_DISABLED) return;
    MemoryManager_CleanCompactingStore(MemoryManager::GetSingleton(), false);
    MemoryManager_CleanPools(MemoryManager::GetSingleton());
    BSTaskThread_sDoUpdateSleep = false;
    if (!uiQueuedCount && !PostProcessQueue.count && (!pGetExternalCountCallback || !pGetExternalCountCallback())) {
        eLoadingQueuedPriority = IO_PRIORITY_NONE;
        BSTaskThread_sDoUpdateSleep = true;
        return;
    }
    if (pLoadQueuedPriorityStartedCallback) pLoadQueuedPriorityStartedCallback();
    eLoadingQueuedPriority = aePriority;
    IOManager_RequeuePrioritiesToNewPriority(this, aePriority, IO_PRIORITY_HIGH);
    unsigned iloadCount;
    {
        unsigned buckets = GetBucketCount(aePriority);
        unsigned post = PostProcessQueue.count;
        iloadCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
    }
    unsigned icurrentCount = iloadCount;
    bool bqueueResult = false;
    size_t waitTime = 0;
    while ((icurrentCount || !bqueueResult) && !BSSystemUtility_QInstance().bQuitRequested) {
        BSTEventSource_Notify(waitEventSource, WAIT_UPDATE);
        if (pLoadQueuedPriorityCallback)
            pLoadQueuedPriorityCallback(static_cast<float>(iloadCount - icurrentCount) / static_cast<float>(iloadCount) * 100.0f);
        size_t delay = uiQueuedCount > PostProcessQueue.count ? 50 : 1;
        waitTime += delay;
        Sleep(static_cast<unsigned long>(delay));
        if (waitTime > 500) {
            IOManagerThread *thread = pThread;
            if (GetCurrentThreadId() != thread->threadID) SetEvent(thread->workEvent);
        }
        bqueueResult = IOManager_UpdateQueue(this);
        {
            unsigned buckets = GetBucketCount(aePriority);
            unsigned post = PostProcessQueue.count;
            icurrentCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
        }
    }
    eLoadingQueuedPriority = IO_PRIORITY_NONE;
    if (pLoadQueuedPriorityCallback) pLoadQueuedPriorityCallback(100.0f);
    MemoryManager_CleanCompactingStore(MemoryManager::GetSingleton(), false);
    MemoryManager_CleanPools(MemoryManager::GetSingleton());
    BSTaskThread_sDoUpdateSleep = true;
}
}   // namespace f4m_141ca3a10

// @f4 0x141ca4090
// IOManager::Pause   iomanager.cpp:1499
namespace f4m_141ca40a0 {
extern "C" void BSTEventSource_Notify(void* self, void* arg);
extern "C" bool BSTaskThread_Pause(void* self);
extern "C" uint8_t BSTaskThread_sDoPauseSleep;

struct Cls_141ca40a0 {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    void* ptr13c0;
    uint8_t unk13c8[0x48];
    void (*fn1410)();
    uint8_t unk1418[0x20];
    uint8_t flag1438;
};

extern "C" void IOManager_Pause(Cls_141ca40a0* self)
{
    uint32_t local = 2;
    BSTEventSource_Notify(&self->unk08, &local);
    BSTaskThread_sDoPauseSleep = 0;
    if (!BSTaskThread_Pause(self->ptr13c0)) {
        void (*fn)() = self->fn1410;
        if (fn != nullptr) {
            fn();
        }
        self->flag1438 = 1;
    }
}
}   // namespace f4m_141ca40a0

// @f4 0x141ca40f0
// IOManager::Resume   iomanager.cpp:1521
namespace f4m_141ca4100 {
extern "C" bool BSTaskThread_Resume(void* self);
extern "C" void BSTEventSource_Notify(void* self, void* arg);

struct Cls_141ca4100 {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    void* ptr13c0;
    uint8_t unk13c8[0x50];
    void (*fn1418)();
    uint8_t unk1420[0x18];
    uint8_t flag1438;
};

extern "C" void IOManager_Resume(Cls_141ca4100* self)
{
    if (BSTaskThread_Resume(self->ptr13c0)) {
        if (self->fn1418 != nullptr) {
            self->fn1418();
        }
        self->flag1438 = 0;
    }
    uint32_t local = 3;
    BSTEventSource_Notify(&self->unk08[0], &local);
}
}   // namespace f4m_141ca4100

// @f4 0x141ca4140
// IOManager::GetThreadID   iomanager.cpp:1677
namespace f4m_141ca4150 {
struct Obj {
    char m_pad[0x1420];
    int m_value;
};

int IOManager_GetThreadID(Obj* self) { return self->m_value; }
}   // namespace f4m_141ca4150

// @f4 0x141ca4150
// IOManager::GetCumulativeBucketCount   iomanager.cpp:1489
namespace f4m_141ca4160 {
// src: PC_PDB_2019 0x141ca4160 (BSMain/IOManager.cpp)
class IOManager
{
public:
    virtual ~IOManager();
    unsigned int GetCumulativeBucketCount(unsigned int aiBucket) const;

private:
    char padAfterVtable[0x13c8 - 0x8];
    volatile int* pBucketCounts;
};

// src: PC_PDB_2019 0x141ca4160
unsigned int IOManager::GetCumulativeBucketCount(unsigned int aiBucket) const
{
    unsigned int uiTotal = 0;
    for (unsigned int i = 0; i <= aiBucket; ++i)
    {
        uiTotal += pBucketCounts[i];
    }
    return uiTotal;
}
}   // namespace f4m_141ca4160

// @f4 0x141ca4180
// IOManager::RegisterResourceDB   iomanager.cpp:1588
namespace f4m_141ca4190 {
struct Object;

struct Object
{
    uint8_t pad0[0x1380];
    unsigned char m1380; // +0x1380
};

void BSTArray_Add(void*);

void IOManager_RegisterResourceDB(Object* apArg1)
{
    BSTArray_Add(&apArg1->m1380);
}
}   // namespace f4m_141ca4190

// @f4 0x141ca41a0
// IOManager::UnregisterAllResourceDB   iomanager.cpp:1594
namespace f4m_141ca41b0 {
struct Object_141ca41b0 {
    char unk0000[0x1380];
    void* buffer;        // 1380
    char unk1388[8];
    unsigned int count;  // 1390
};

// src: reasoned; clears the count when there is a buffer. Name unknown.
void IOManager_UnregisterAllResourceDB(Object_141ca41b0* object)
{
    if (object->buffer) {
        object->count = 0;
    }
}
}   // namespace f4m_141ca41b0

// @f4 0x141ca41c0
// IOManager::Notify   iomanager.cpp:1666
namespace f4m_141ca41d0 {
struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventCode
{
    uint32_t value;
};

struct EventOwner
{
    void* vtable;
    EventSource events;
};

void BSTEventSource_Notify(EventSource* source, const EventCode& event);

void IOManager_Notify(EventOwner* owner, EventCode event)
{
    BSTEventSource_Notify(&owner->events, event);
}
}   // namespace f4m_141ca41d0

// @f4 0x141ca4220
// IOManager::GetBestTask   iomanager.cpp:1201
namespace f4m_141ca4230 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4230 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4230
unsigned __int64 IOManager::GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey)
{
    unsigned __int64 uiResultKey = 0x7ffffffffffffffULL;
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = uiResultKey;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aMinKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aMinKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aMinKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aMinKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    if (pBest)
        uiResultKey = pBest->iKey;
    _mm_mfence();
    Ctrl.Decrement();
    return uiResultKey;
}
}   // namespace f4m_141ca4230

// @f4 0x141ca4330
// IOManager::GetFirstGreaterEqual   iomanager.cpp:1235
namespace f4m_141ca4340 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4340 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4340
void IOManager::GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = 0x7ffffffffffffffULL;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aiKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aiKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aiKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aiKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    _mm_mfence();
    Ctrl.Decrement();
}
}   // namespace f4m_141ca4340

// @f4 0x141ca4460
// IOManager::OnRequestQueuedCB   iomanager.cpp:738
namespace f4m_141ca4470 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* pIOManager;

struct FUN_141ca4470_Struct {
    uint8_t unk00[0x40];
    uint32_t threadId;
    uint8_t unk44[0x44];
    void* event;
};

extern "C" void IOManager_OnRequestQueuedCB()
{
    FUN_141ca4470_Struct* obj = *reinterpret_cast<FUN_141ca4470_Struct**>(
        reinterpret_cast<uint8_t*>(pIOManager) + 0x13C0);
    if (GetCurrentThreadId() != obj->threadId) {
        SetEvent(obj->event);
    }
}
}   // namespace f4m_141ca4470

// @f4 0x141ca44a0
// IOManager::InstallSystemTask   iomanager.cpp:1736
namespace f4m_141ca44b0 {
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* semaphore;
    uintptr_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

struct LockScope
{
    CriticalSection* section;

    void Enter(CriticalSection* lock)
    {
        section = lock;
        EnterCriticalSection(section);
    }

    void Leave()
    {
        if (section)
            LeaveCriticalSection(section);
    }
};

struct PendingEntry
{
    const void* dispatch;
    volatile long references;
    PendingEntry* previous;
    PendingEntry* next;
};

struct PendingRegistry
{
    std::aligned_storage<0x1398, 8>::type registryState;
    CriticalSection lock;
    std::aligned_storage<0x20, 8>::type queueState;
    PendingEntry* head;
};

void IOManager_InstallSystemTask(PendingRegistry* registry, PendingEntry* entry)
{
    LockScope scope;
    scope.Enter(&registry->lock);
    _InterlockedIncrement(&entry->references);
    if (registry->head)
    {
        entry->next = registry->head;
        entry->previous = registry->head->next;
        registry->head->previous->next = entry;
        registry->head->previous = entry;
    }
    else
    {
        registry->head = entry;
        entry->previous = entry;
        entry->next = entry;
    }
    scope.Leave();
}
}   // namespace f4m_141ca44b0

// @f4 0x141ca45b0
// IOManager::SetThreadAffinityEnabled   iomanager.cpp:1800
namespace f4m_141ca45c0 {
// Does nothing (an empty override or callback).
void IOManager_SetThreadAffinityEnabled()
{
}
}   // namespace f4m_141ca45c0

// @f4 0x141ca45c0
// IOManager::OnTaskLoopExit   iomanager.cpp:1649
namespace f4m_141ca45d0 {
void BSResource_IEntryDB_FlushPostFlushNotify(void* target, uint32_t index);

struct Entry_FUN_141ca45d0 {
    void* target;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryIterator_FUN_141ca45d0 {
    EntryIterator_FUN_141ca45d0(Entry_FUN_141ca45d0* entry) : entry(entry) {}
    bool operator!=(const EntryIterator_FUN_141ca45d0& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    Entry_FUN_141ca45d0* operator->() const { return entry; }

    Entry_FUN_141ca45d0* entry;
};

struct EntryArray_FUN_141ca45d0 : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator_FUN_141ca45d0 begin() { return size == 0 ? 0 : (Entry_FUN_141ca45d0*)data; }
    EntryIterator_FUN_141ca45d0 end() { return size == 0 ? 0 : (Entry_FUN_141ca45d0*)data + size; }
};

struct Owner_FUN_141ca45d0 {
    uint8_t unk0000[0x1380];
    EntryArray_FUN_141ca45d0 entries;  // +0x1380
};

void IOManager_OnTaskLoopExit(Owner_FUN_141ca45d0* owner)
{
    EntryIterator_FUN_141ca45d0 it = owner->entries.begin();
    EntryIterator_FUN_141ca45d0 last = owner->entries.end();
    for (; it != last; ++it) {
        void* target = it->target;
        for (uint32_t i = 0; i < 8; ++i) {
            BSResource_IEntryDB_FlushPostFlushNotify(target, i);
        }
    }
}
}   // namespace f4m_141ca45d0

// @f4 0x141ca4650
// IOManager::OnProcessResources   iomanager.cpp:1610
namespace f4m_141ca4660 {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6d580
    class IEntryDB
    {
    public:
        bool LoadIfSameOrBetter(unsigned int priority, bool loaded);
        void FlushPostFlushNotify(unsigned int priority); // src: PC_PDB_2019 0x141b6d380
    };
}

// src: PC_PDB_2019 0x141ca4660
enum BSTaskManagerWaitAction : int;
struct BSTaskManagerTaskCycleComleteEvent;

// src: reasoned from the event source base sizes and listener arrays
template <class Event>
class BSTEventSource
{
    struct SinkList : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkList sinks;
    SinkList pendingRegisters;
    SinkList pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x141ca4660
class IOManager : public BSTEventSource<BSTaskManagerWaitAction>,
                  public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    virtual ~IOManager();

private:
    // src: reasoned from resource loading and notification use
    struct DBEntry
    {
        BSResource::IEntryDB* database;
        unsigned int flushInterval;
        unsigned int minimumBucket;
        unsigned int loadsUntilFlush;
        bool loaded;
    };

    // src: PC_PDB_2019 0x141ca4660 (queue storage bounded by the resource array)
    typedef std::aligned_storage<4736, 8>::type ProcessQueue;
    struct ResourceArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        DBEntry* begin()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data);
        }

        DBEntry* end()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data) + size;
        }
    };

    __declspec(align(128)) ProcessQueue PostProcessQueue;
    ResourceArray ResourceDBA;

    bool OnProcessResources(unsigned __int64 aiKey);
};

// src: PC_PDB_2019 0x141ca4660
bool IOManager::OnProcessResources(unsigned __int64 aiKey)
{
    const uint8_t keyPriority = static_cast<uint8_t>(aiKey >> 56);
    const unsigned int priority = keyPriority < 7 ? keyPriority : 7;

    const unsigned int bucket = static_cast<uint8_t>(aiKey >> 48);
    bool loaded = false;
    DBEntry* entry = ResourceDBA.begin();
    DBEntry* const end = ResourceDBA.end();
    for (; entry != end; ++entry)
    {
        if (loaded)
            break;

        if (bucket >= entry->minimumBucket)
        {
            // Q14: Keep the assignment in the condition to preserve both counter reset paths.
            if ((loaded = entry->loaded = entry->database->LoadIfSameOrBetter(priority, entry->loaded)))
            {
                if (--entry->loadsUntilFlush == 0)
                {
                    unsigned int level = 0;
                    do
                    {
                        entry->database->FlushPostFlushNotify(level);
                    } while (++level < 8);
                    entry->loadsUntilFlush = entry->flushInterval;
                }
            }
            else
            {
                entry->loadsUntilFlush = entry->flushInterval;
            }
        }
    }
    return loaded;
}
}   // namespace f4m_141ca4660

// @f4 0x141ca4750
// IOManager::ScheduleTask   iomanager.cpp:814
namespace f4m_141ca4760 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4760 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (apObject != pOldPtr)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (arPtr.m_pObject != pOldPtr)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TSortKey, class TAccess>
class BSTIntrusiveRBTree : protected TAccess
{
public:
    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4760
bool IOManager::ScheduleTask(IOTask* apTask)
{
    unsigned int uiCtrl = Ctrl.Get();
    IOTask* pcurr = apTask;
    BSSafeSleep sleeper;
    for (;;)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        unsigned int uiActual = Ctrl.CAS(uiExpected, uiExpected + 1);
        uiCtrl = uiActual;
        if (uiActual == uiExpected)
        {
            if (apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = _InterlockedExchangeAdd((long*)&Ctrl.Value, -1);
            --uiCtrl;
        }
        sleeper.Sleep();
    }

    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Insert(pSchedRoot, apTask, pcurr);
    bool bInserted = (apTask == pcurr);
    if (bInserted)
    {
        apTask->IncRefCount();
        if (!pSchedLowest || apTask->iKey < pSchedLowest->iKey)
        {
            pSchedLowest = apTask;
        }
        _mm_mfence();
    }
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiExpectedRelease;
    do
    {
        uiExpectedRelease = uiRelease;
        uiRelease = Ctrl.CAS(uiExpectedRelease, uiExpectedRelease - 0x80000000);
    }
    while (uiRelease != uiExpectedRelease);
    return bInserted;
}
}   // namespace f4m_141ca4760

// @f4 0x141ca4870
// IOManager::UnscheduleTask   iomanager.cpp:877
namespace f4m_141ca4880 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4880 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (apObject != pOldPtr)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (arPtr.m_pObject != pOldPtr)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};


// src: PC_PDB_2019 0x141ca4880
bool IOManager::UnscheduleTask(IOTask* apTask)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    while (true)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl == uiExpected)
        {
            if (!apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = Ctrl.Decrement();
        }
        sleeper.Sleep();
    }

    if (apTask == pSchedLowest)
    {
        pSchedLowest = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(apTask);
    }
    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Remove(apTask);
    apTask->ppRoot = 0;
    apTask->pLeft = 0;
    apTask->pRight = 0;
    apTask->DecRefCount();
    _mm_mfence();
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiActual = uiRelease;   // Q14: the value the last compare-and-swap returned, kept for the bytes (the PDB lists no such local)
    do
    {
        uiRelease = uiActual;
        uiActual = Ctrl.CAS(uiRelease, uiRelease - 0x80000000);
    } while (uiActual != uiRelease);
    return true;
}
}   // namespace f4m_141ca4880

// @f4 0x141ca49b0
// IOManager::FinishTask   iomanager.cpp:1036
namespace f4m_141ca49c0 {
class Job {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Run();
    uint64_t handle;
    uint8_t unk10[0x24];
    uint32_t state;
};

class JobManager_FUN_141ca49c0 {
public:
    void IOManager_FinishTask(Job* job);
    uint8_t unk00[0x13c8];
    int32_t* counters;
    uint8_t unk13d0[0x5c];
    int32_t total;
    int32_t pending;
};

bool IOManager_UnscheduleTask(JobManager_FUN_141ca49c0* manager, Job* job);

void JobManager_FUN_141ca49c0::IOManager_FinishTask(Job* job)
{
    job->state = 4;
    job->Run();
    job->state = 5;
    if (IOManager_UnscheduleTask(this, job)) {
        uint64_t key = job->handle;
        uint32_t index = (uint32_t)(key >> 0x38) * 5 + (uint8_t)(key >> 0x30);
        _InterlockedDecrement((long*)&counters[index]);
        _InterlockedDecrement((long*)&total);
        _InterlockedDecrement((long*)&pending);
    }
}
}   // namespace f4m_141ca49c0

// @f4 0x141ca4bc0
// IOTask::IOTask   iomanager.cpp:429
namespace f4m_141ca4bd0 {
enum IO_TASK_PRIORITY : unsigned char;
enum BS_TASK_STATE : int;

extern volatile long IOTask_iTotalIOTaskCount;

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    bool bPausable;
};

IOTask::IOTask(IO_TASK_PRIORITY aePriority, bool abPausable)

{
    iKey = 0;
    pLeft = nullptr;
    pRight = nullptr;
    ppRoot = nullptr;
    uiParentAndBlack = 0;
    eState = static_cast<BS_TASK_STATE>(0);
    iRefCount = 0;
    bPausable = abPausable;
    _InterlockedIncrement(&IOTask_iTotalIOTaskCount);
    iKey = (iKey & 0x00ffffffffffffffULL) + (static_cast<unsigned __int64>(aePriority) << 56);
}
}   // namespace f4m_141ca4bd0

// @f4 0x141ca4c20
// IOTask::~IOTask   iomanager.cpp:435
namespace f4m_141ca4c30 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142e2e368;
extern "C" long IOTask_iTotalIOTaskCount;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void IOTask_dtor(Obj* self) { self->m_vt = &DAT_142e2e368; _InterlockedDecrement(&IOTask_iTotalIOTaskCount); }
}   // namespace f4m_141ca4c30

// @f4 0x141ca4c40
// IOTask::GetDescription   iomanager.cpp:488
namespace f4m_141ca4c50 {
// IOTask_GetDescription: AttachDistant3DTask virtual slot 1. Copies the default
// name "Unnamed" into the caller's buffer and reports failure.
// The receiver (rcx) is unused by the original routine.
bool IOTask_GetDescription(void* receiver, char* dest, unsigned int count)
{
    (void)receiver;
    strncpy_s(dest, (size_t)count + 1, "Unnamed", (size_t)count);
    return false;
}
}   // namespace f4m_141ca4c50

// @f4 0x141ca4c70
// IOTask::Run   iomanager.cpp:442
namespace f4m_141ca4c80 {
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void IOTask_Run(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}
}   // namespace f4m_141ca4c80

// @f4 0x141ca4c80
// IOTask::Cancel   iomanager.cpp:472
namespace f4m_141ca4c90 {
class AttachDistant3DTask;

void IOTask_Cancel(AttachDistant3DTask*)
{
}
}   // namespace f4m_141ca4c90

// @f4 0x141ca4c90
// IOTask::Process   iomanager.cpp:455
namespace f4m_141ca4ca0 {
class AddCellGrassTask;

bool IOTask_Process(const AddCellGrassTask*)
{
    return false;
}
}   // namespace f4m_141ca4ca0

// @f4 0x141ca4ca0
// IOTask::PostProcess   iomanager.cpp:459
namespace f4m_141ca4cb0 {
class AudioLoadForPlaybackTask;

void IOTask_PostProcess(AudioLoadForPlaybackTask*)
{
}
}   // namespace f4m_141ca4cb0

// @f4 0x141ca4cb0
// IOTask::Requeue   iomanager.cpp:467
namespace f4m_141ca4cc0 {
extern void* pIOManager;
void IOManager_RequeueTask(void*, void*, int);

void IOTask_Requeue(void* apArg1, int apArg2)
{
    IOManager_RequeueTask(pIOManager, apArg1, apArg2);
}
}   // namespace f4m_141ca4cc0

// @f4 0x141ca4cd0
// IOTask::GenerateKey   iomanager.cpp:462
namespace f4m_141ca4ce0 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class IOTask {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca4ce0
void IOTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141ca4ce0

// @f4 0x141ca4d20
// IOTask::TryCompleteTask   iomanager.cpp:448
namespace f4m_141ca4d30 {
class Task_141ca4d30 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
};

// src: reasoned; runs vtable slot 2 and returns true. Name unknown.
bool IOTask_TryCompleteTask(Task_141ca4d30* task)
{
    task->Slot02();
    return true;
}
}   // namespace f4m_141ca4d30

// @f4 0x141ca4d40
// IOSystemTask::IOSystemTask   iomanager.cpp:1790
namespace f4m_141ca4d50 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct B { unsigned int m8; B() : m8(0) {} };
// src: RTTI
struct IOSystemTask : B { virtual ~IOSystemTask(); char p10[4]; unsigned __int64 m10; unsigned __int64 m18; IOSystemTask(); };
// src: RTTI
IOSystemTask::IOSystemTask() : m10(0), m18(0) {}
}   // namespace f4m_141ca4d50

// @f4 0x141ca4d70
// IOSystemTask::~IOSystemTask   iomanager.cpp:1794
namespace f4m_141ca4d80 {
// The destructor of IOSystemTask: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IOSystemTask {
public:
    virtual ~IOSystemTask();
};

IOSystemTask::~IOSystemTask()
{
}
}   // namespace f4m_141ca4d80

// @f4 0x141ca4d90
// <lambda_05ba3c6c356cefee3a53f3eba55e51c1>::<lambda_05ba3c6c356cefee3a53f3eba55e51c1>   iomanager.cpp:191
namespace f4m_141ca4da0 {
void* lambda_05ba3c6c_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141ca4da0

// @f4 0x141ca4da0
// <lambda_05ba3c6c356cefee3a53f3eba55e51c1>::operator()   iomanager.cpp:191
namespace f4m_141ca4db0 {
struct Ctx_141ca4db0;

struct Inner_141ca4db0
{
	char pad[0xc0];
	Ctx_141ca4db0* ctx;
};

struct Outer_141ca4db0
{
	Inner_141ca4db0* inner;
};

void IOManager_OnProcessSystemTasks(Ctx_141ca4db0* ctx);
void* IOManager_GetBestTask(Ctx_141ca4db0* ctx, int64_t* key, void* arg);
bool IOManager_OnProcessResources(Ctx_141ca4db0* ctx, void* result);

void* lambda_05ba3c6c_op_call(Outer_141ca4db0* self, int64_t* key, void* arg)
{
	void* result;
	do {
		IOManager_OnProcessSystemTasks(self->inner->ctx);
		result = IOManager_GetBestTask(self->inner->ctx, key, arg);
		if (*key != 0)
			break;
	} while (IOManager_OnProcessResources(self->inner->ctx, result));
	return result;
}
}   // namespace f4m_141ca4db0

// @f4 0x141ca4e40
// <lambda_ebe25101afefc9c5af24be2359b75e97>::operator()   iomanager.cpp:936
namespace f4m_141ca4e50 {
struct JobWorker {
    uint8_t unk00[0x40];
    DWORD threadId;
    uint8_t unk44[0x44];
    HANDLE wakeEvent;
};

struct JobManager {
    uint8_t unk0000[0x13c0];
    JobWorker* worker;
    volatile long* queueCounts;
    uint8_t unk13d0[0x5c];
    volatile long pending;
    volatile long total;
};

struct Job {
    uint64_t unk00;
    uint64_t key;
    uint8_t unk10[0x24];
    volatile long state;
};

bool IOManager_ScheduleTask(JobManager* manager);

struct JobQueue {
    bool lambda_ebe25101_op_call(Job* job);

    JobManager* manager;
};

// Moves the job from its current state to queued.
bool JobQueue::lambda_ebe25101_op_call(Job* job) {
    long state = job->state;
    if (state != 6 && _InterlockedCompareExchange(&job->state, 2, state) == state) {
        if (IOManager_ScheduleTask(manager)) {
    uint64_t key = job->key;
    _InterlockedIncrement(&manager->queueCounts[static_cast<uint8_t>(key >> 48) + static_cast<uint32_t>(key >> 56) * 5]);
    _InterlockedIncrement(&manager->pending);
    _InterlockedIncrement(&manager->total);
    job->state = 1;
    JobWorker* worker = manager->worker;
    if (GetCurrentThreadId() != worker->threadId) {
        SetEvent(worker->wakeEvent);
    }
    return true;
        }
        job->state = state;
    }
    return false;
}
}   // namespace f4m_141ca4e50

// @f4 0x141ca4f20
// <lambda_15ebfcc2adbc6197d977024eab38e4a6>::operator()   iomanager.cpp:1541
namespace f4m_141ca4f30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca4f30 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class lambda_15ebfcc2adbc6197d977024eab38e4a6;

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;
    friend class lambda_15ebfcc2adbc6197d977024eab38e4a6;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    __forceinline static IOTask* Iterate(IOTask* apNode)
    {
        IOTask* pResult = 0;
        IOTask* pCurr = apNode;
        if (apNode)
        {
            IOTask* pRight = apNode->pRight;
            if (pRight)
            {
                pResult = pRight;
                while (pResult->pLeft)
                {
                    pResult = pResult->pLeft;
                }
            }
            else
            {
                IOTask* pParent = reinterpret_cast<IOTask*>(apNode->uiParentAndBlack & ~1ULL);
                while (pParent && !pResult)
                {
                    if (pParent->pLeft == pCurr)
                    {
                        pResult = pParent;
                    }
                    else
                    {
                        pCurr = pParent;
                        pParent = reinterpret_cast<IOTask*>(pCurr->uiParentAndBlack & ~1ULL);
                    }
                }
            }
        }
        return pResult;
    }
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};



// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is IOManager::CancelAllTasks.
// src: PDB 1.10.155 (the closure type: its capture member and its call operator)
class lambda_15ebfcc2adbc6197d977024eab38e4a6
{
public:
    IOManager* __this;

    void operator()(NiPointer<IOTask>& arspPtr) const;
};

// src: PDB 1.10.155 0x141ca4f30
void lambda_15ebfcc2adbc6197d977024eab38e4a6::operator()(NiPointer<IOTask>& arspPtr) const
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = __this->Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = __this->Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    if (__this->pSchedLowest == arspPtr.m_pObject)
    {
        arspPtr = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(arspPtr.m_pObject);
    }
    else
    {
        arspPtr = __this->pSchedLowest;
    }
    _mm_mfence();
    __this->Ctrl.Decrement();
}
}   // namespace f4m_141ca4f30

// @f4 0x141ca5070
// <lambda_c980855c2dd0fa23efe263bc6f07a664>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141ca5080 {
struct BSResource_Entry;

struct BSResource_RHandleType {
    unsigned int pEntry;
};

extern void *DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void *pStreamer, BSResource_Entry *pEntry, unsigned int pEntryInt);

// Lambda operator for IOManager texture rescheduling // src: PDB 1.10.155
bool lambda_c980855c_op_call(BSResource_RHandleType *aHandle, BSResource_Entry **ppEntry)
{
    BSResource_Entry *pEntry = *ppEntry;
    if (pEntry != nullptr) {
        void *pStreamer = (void *)((char *)DAT_1458d0800 + 0x200);
        unsigned int entryId = aHandle->pEntry;
        BSResource_Streamer_RescheduleEntry(pStreamer, pEntry, entryId);
    }
    return false;
}
}   // namespace f4m_141ca5080

// @f4 0x141ca5100
// <lambda_f470e759128660766c96343c8b7a179b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141ca5110 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f470e759_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141ca5110

// @f4 0x141ca5120
// <lambda_f470e759128660766c96343c8b7a179b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141ca5130 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_f470e759(void* item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141ca5130

// @f4 0x141ca5150
// BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>::Add<BSResource::IEntryDB *,unsigned int,unsigned int>   bstarray.inl:653
namespace f4m_141ca5160 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};



unsigned int BSTArray_Add(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned int)auiArg2;
	v1->uc = (unsigned int)auiArg3;
	v1->u10 = (unsigned int)auiArg2;
	v1->u14 = 0;
	}
	}
	return r0;
}
}   // namespace f4m_141ca5160

// @f4 0x141ca52a0
// Find<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>,BSTArrayHeapAllocator,B   bstarrayalg.h:197
namespace f4m_141ca52b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ca52b0

// @f4 0x141ca52f0
// Find<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>   bstarrayalg.h:220
namespace f4m_141ca5300 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& array, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ca5300

// @f4 0x141ca5340
// Find<BSTEventSink<enum BSTaskManagerWaitAction> *,ArrayEqualFunctor<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTEventSink<enum BSTaskManagerWaitAction> *>,BSTArrayHeapAllocator,BSTEventSink<enum B   bstarrayalg.h:197
namespace f4m_141ca5350 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ca5350

// @f4 0x141ca5390
// Find<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator,BSTEventSink<enum BSTaskManagerWaitAction> *>   bstarrayalg.h:220
namespace f4m_141ca53a0 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSTaskManagerWaitActionPtrArray& array, BSTEventSinkBSTaskManagerWaitAction*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerWaitAction**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ca53a0

// @f4 0x141ca53e0
// IsInArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>,BSTArrayHeapAlloca   bstarrayalg.h:305
namespace f4m_141ca53f0 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTaskManagerTaskCycleComleteEvent* a, const BSTEventSinkBSTaskManagerTaskCycleComleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& array, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& key, BSTEventSinkBSTaskManagerTaskCycleComleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ca53f0

// @f4 0x141ca5440
// IsInArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>   bstarrayalg.h:310
namespace f4m_141ca5450 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& array, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ca5450

// @f4 0x141ca54a0
// IsInArray<BSTEventSink<enum BSTaskManagerWaitAction> *,ArrayEqualFunctor<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTEventSink<enum BSTaskManagerWaitAction> *>,BSTArrayHeapAllocator,BSTEventSink<e   bstarrayalg.h:305
namespace f4m_141ca54b0 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction>*, BSTEventSink<BSTaskManagerWaitAction>*>: tells whether two items are the same.
struct BSTEventSinkBSTaskManagerWaitActionEqualFunctor {
    bool operator()(const BSTEventSinkBSTaskManagerWaitAction* a, const BSTEventSinkBSTaskManagerWaitAction* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTaskManagerWaitActionPtrArray& array, BSTEventSinkBSTaskManagerWaitAction*& key, BSTEventSinkBSTaskManagerWaitActionEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTaskManagerWaitAction**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ca54b0

// @f4 0x141ca5500
// IsInArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator,BSTEventSink<enum BSTaskManagerWaitAction> *>   bstarrayalg.h:310
namespace f4m_141ca5510 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTaskManagerWaitActionPtrArray& array, BSTEventSinkBSTaskManagerWaitAction*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerWaitAction**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ca5510

// @f4 0x141ca5560
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::LeftRight>   bstintrusiverbtree.h:45
namespace f4m_141ca5570 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_141ca5570(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141ca5570

// @f4 0x141ca55d0
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::LeftRight>   bstintrusiverbtree.h:547
namespace f4m_141ca55e0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141ca55e0

// @f4 0x141ca5710
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::RightLeft>   bstintrusiverbtree.h:547
namespace f4m_141ca5720 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141ca5720

// @f4 0x141ca5850
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::LeftRight>   bstintrusiverbtree.h:491
namespace f4m_141ca5860 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_141ca5860

// @f4 0x141ca59a0
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::RightLeft>   bstintrusiverbtree.h:491
namespace f4m_141ca59b0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_141ca59b0

// @f4 0x141ca5af0
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::Rotate<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::LeftRight>   bstintrusiverbtree.h:436
namespace f4m_141ca5b00 {
struct TaggedTreeNode141ca5b00 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode141ca5b00* left;
    TaggedTreeNode141ca5b00* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_141ca5b00(TaggedTreeNode141ca5b00*& root, TaggedTreeNode141ca5b00* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode141ca5b00* pivot = node->right;
    TaggedTreeNode141ca5b00* parent = reinterpret_cast<TaggedTreeNode141ca5b00*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode141ca5b00* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_141ca5b00

// @f4 0x141ca5b60
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::Rotate<BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::RightLeft>   bstintrusiverbtree.h:436
namespace f4m_141ca5b70 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_141ca5b70(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_141ca5b70

// @f4 0x141ca5bd0
// std::move<IOTask * &>   type_traits:1790
namespace f4m_141ca5be0 {
void* std_move(void* value)
{
    return value;
}
}   // namespace f4m_141ca5be0

// @f4 0x141ca5be0
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141ca5bf0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141ca5bf0

// @f4 0x141ca5c00
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141ca5c10 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141ca5c10

// @f4 0x141ca5c20
// BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>::BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141ca5c30 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141ca5c30

// @f4 0x141ca5ca0
// BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::BSTEventSource<BSTaskManagerTaskCycleComleteEvent>   bstevent.h:126
namespace f4m_141ca5cb0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CA5CB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CA5CB0();
};

// Starts unlocked with empty lists.
LockedLists141CA5CB0::LockedLists141CA5CB0() : flag(false)
{
}
}   // namespace f4m_141ca5cb0

// @f4 0x141ca5d10
// BSTEventSource<enum BSTaskManagerWaitAction>::BSTEventSource<enum BSTaskManagerWaitAction>   bstevent.h:126
namespace f4m_141ca5d20 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CA5D20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CA5D20();
};

// Starts unlocked with empty lists.
LockedLists141CA5D20::LockedLists141CA5D20() : flag(false)
{
}
}   // namespace f4m_141ca5d20

// @f4 0x141ca5dc0
// BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1>::PtrMultiProdCons<IOTask,512,1>   bstlocklessqueue.h:193
namespace f4m_141ca5dd0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}
}   // namespace f4m_141ca5dd0

// @f4 0x141ca5e00
// BSTaskManagerTaskCycleComleteEvent::BSTaskManagerTaskCycleComleteEvent   iomanager.h:185
namespace f4m_141ca5e10 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Owner_141ca5e10 {
    unsigned long thread;  // 00
};

// src: Windows import (GetCurrentThreadId); records the calling thread and returns the object. Name unknown.
Owner_141ca5e10* BSTaskManagerTaskCycleComleteEvent_ctor(Owner_141ca5e10* owner)
{
    owner->thread = GetCurrentThreadId();
    return owner;
}
}   // namespace f4m_141ca5e10

// @f4 0x141ca5e20
// IOManagerThread::IOManagerThread   iomanager.cpp:152
namespace f4m_141ca5e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x78];
    void* m80; // +0x80
    void* m88; // +0x88
    unsigned char m90; // +0x90
    uint8_t pad91[0x2f];
    void* mc0; // +0xc0
    unsigned char mc8; // +0xc8
};

extern unsigned char DAT_142e2e338[];
extern unsigned char DAT_142e2e3d8[];
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void BSThread_ctor(void*, void*);

void* IOManagerThread_ctor(Object* apArg1, void* apArg2)
{
    BSThread_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142e2e338;
    (&apArg1->m80)[0] = 0;
    apArg1->m88 = CreateEventA(0, 0, 0, 0);
    (&apArg1->mc0)[0] = apArg2;
    (&apArg1->m0)[0] = DAT_142e2e3d8;
    (&apArg1->m90)[0] = 0;
    apArg1->mc8 = 0;
    return apArg1;
}
}   // namespace f4m_141ca5e30

// @f4 0x141ca5e90
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ca5ea0 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ca5ea0

// @f4 0x141ca5ed0
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ca5ee0 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ca5ee0

// @f4 0x141ca5f10
// BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>::~BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ca5f20 {
struct IOManager_DBEntry;  // IOManager::DBEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IOManager_DBEntryArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ca5f20

// @f4 0x141ca5fb0
// BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::~BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
namespace f4m_141ca5fc0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141ca5fc0

// @f4 0x141ca6050
// BSTEventSource<enum BSTaskManagerWaitAction>::~BSTEventSource<enum BSTaskManagerWaitAction>
namespace f4m_141ca6060 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141ca6060

// @f4 0x141ca6100
// IOManagerThread::~IOManagerThread   iomanager.cpp:154
namespace f4m_141ca6110 {
void BSThread_dtor(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        BSThread_dtor(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void IOManagerThread_dtor(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace f4m_141ca6110

// @f4 0x141ca6130
// NiPointer<IOTask>::operator=   nismartpointer.h:155
namespace f4m_141ca6140 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141ca6140

// @f4 0x141ca6270
// BSTaskThread::`scalar deleting destructor'
namespace f4m_141ca6280 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e2e338[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BSTaskThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e2e338;
    CloseHandle(apArg1->m88);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ca6280

// @f4 0x141ca62e0
// IOManager::DBEntry::`scalar deleting destructor'
namespace f4m_141ca62f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IOManager_DBEntry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ca62f0

// @f4 0x141ca6330
// IOManager::`scalar deleting destructor'
namespace f4m_141ca6340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IOManager_dtor(void*, int);

void* IOManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IOManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141ca6340

// @f4 0x141ca6390
// IOManagerThread::`scalar deleting destructor'
namespace f4m_141ca63a0 {
extern const unsigned char DAT_142e2e338[];  // BSTaskThread vtable  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];         // MemoryManager initialization buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                // MemoryManager initialization fence  // src: PDB 1.10.155

extern "C" __declspec(dllimport) int CloseHandle(void* hObject);  // src: PDB 1.10.155

void BSThread_dtor(void* thread);  // BSThread::~BSThread  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* memory, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// src: PDB 1.10.155 (IOManagerThread : BSTaskThread; only the members this function touches).
struct IOManagerThread
{
    const void* vftable;  // 0x00
    char pad08[0x80];     // 0x08
    void* taskEvent;      // 0x88, TaskEvent.hEvent
};

// IOManagerThread::`scalar deleting destructor'  // src: PDB 1.10.155
IOManagerThread* IOManagerThread_scalar_deleting_destructor(IOManagerThread* self, int flags)
{
    self->vftable = DAT_142e2e338;
    CloseHandle(self->taskEvent);
    BSThread_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141ca63a0

// @f4 0x141ca6400
// IOSystemTask::`scalar deleting destructor'
namespace f4m_141ca6410 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IOSystemTask, vtable slot 0 is its scalar deleting destructor)
class IOSystemTask
{
public:
	virtual ~IOSystemTask() {}

	void* IOSystemTask_scalar_deleting_destructor(unsigned int flags);
};

void* IOSystemTask::IOSystemTask_scalar_deleting_destructor(unsigned int flags)
{
	this->IOSystemTask::~IOSystemTask();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141ca6410

// @f4 0x141ca6450
// IOTask::`scalar deleting destructor'
namespace f4m_141ca6460 {
extern volatile long IOTask_iTotalIOTaskCount;
extern const void* const DAT_142e2e368[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI IOTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteIOTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e2e368;
    _InterlockedDecrement(&IOTask_iTotalIOTaskCount);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141ca6460

// @f4 0x141ca64c0
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141ca64d0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141ca64d0

// @f4 0x141ca6520
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141ca6530 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTaskManagerWaitAction* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::Add(BSTEventSinkBSTaskManagerWaitAction* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTaskManagerWaitAction**>(data)[index]) BSTEventSinkBSTaskManagerWaitAction*(item);
    }
    return index;
}
}   // namespace f4m_141ca6530

// @f4 0x141ca6580
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ca6590 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace f4m_141ca6590

// @f4 0x141ca65c0
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ca65d0 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
}
}   // namespace f4m_141ca65d0

// @f4 0x141ca6600
// BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ca6610 {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IOManager_DBEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(IOManager::DBEntry) */);
}
}   // namespace f4m_141ca6610

// @f4 0x141ca6650
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ca6660 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ca6660

// @f4 0x141ca6680
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ca6690 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ca6690

// @f4 0x141ca66b0
// BSTArray<IOManager::DBEntry,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ca66c0 {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IOManager_DBEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ca66c0

// @f4 0x141ca66e0
// BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1>::Clear   bstlocklessqueue.h:202
namespace f4m_141ca66f0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141ca66f0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141ca66f0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x200];  // 0
    Bucket_141ca66f0 buckets[4];    // 1000
};

void Object_141ca66f0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141ca66f0

// @f4 0x141ca67c0
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::Insert   bstintrusiverbtree.h:94
namespace f4m_141ca67d0 {
class IOTask {
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
};

struct IOManagerScheduleAccess {
    static uint64_t GetKey(const IOTask* n) { return n->iKey; }
};

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141ca67d0
template <>
void BSTIntrusiveRBTree<IOTask, uint64_t, IOManagerScheduleAccess>::Insert(
    IOTask*& arpTreeRoot,
    IOTask* apInsertNode,
    IOTask*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    IOTask* pparent;
    IOTask* pcurrent = arpTreeRoot;
    uint64_t insertKey = IOManagerScheduleAccess::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t curKey = IOManagerScheduleAccess::GetKey(pcurrent);

        pparent = pcurrent;
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        IOTask* cur = apInsertNode;
        IOTask* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < IOManagerScheduleAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                IOTask* grandParent = reinterpret_cast<IOTask*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141ca67d0

// @f4 0x141ca6900
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ca6910 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace f4m_141ca6910

// @f4 0x141ca6930
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ca6940 {
struct ArrayEntry;

int BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry** entries,
    uint32_t destination, uint32_t source, uint32_t moveCount, uint32_t entrySize);

struct PointerArray {
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int BSTArray_MoveItems(uint32_t destination, uint32_t source, uint32_t moveCount);
};

int PointerArray::BSTArray_MoveItems(uint32_t destination, uint32_t source, uint32_t moveCount)
{
    return BSTArrayBase_MoveItems(&count, entries, destination, source, moveCount, sizeof(*entries));
}
}   // namespace f4m_141ca6940

// @f4 0x141ca6960
// BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1>::Next   bstlocklessqueue.h:289
namespace f4m_141ca6970 {
struct Queue_141ca6970
{
    void* slots[512];      // 0x0000
    volatile long readIndex;    // 0x1000
    uint8_t pad1004[0x7c];
    volatile long cleanIndex;   // 0x1080
    uint8_t pad1084[0x7c];
    volatile long writeIndex;   // 0x1100

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

void* Queue_141ca6970::BSTLocklessQueue_PtrMultiProdCons_Next()
{
    long read = readIndex;
    while (read != writeIndex)
    {
        if (_InterlockedCompareExchange(&readIndex, read + 1, read) == read)
        {
            void* item = slots[read & 0x1ff];
            slots[read & 0x1ff] = 0;
            _mm_mfence();
            long clean = cleanIndex;
            while (slots[cleanIndex & 0x1ff] == 0)
            {
                if (cleanIndex == readIndex)
                    break;
                if (_InterlockedCompareExchange(&cleanIndex, clean + 1, clean) != clean)
                    break;
                clean = cleanIndex;
            }
            return item;
        }
        read = readIndex;
    }
    return 0;
}
}   // namespace f4m_141ca6970

// @f4 0x141ca6a20
// BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::Notify   bstevent.h:207
namespace f4m_141ca6a30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141ca6a30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141ca6a30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141ca6a30;
class Unknown141ca6a30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141ca6a30 {
public:
    virtual ~UnknownSink141ca6a30();
    virtual int ProcessEvent(const UnknownEvent141ca6a30* event, Unknown141ca6a30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141ca6a30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141ca6a30*> sinks;
    BSTArray<UnknownSink141ca6a30*> pendingRegisters;
    BSTArray<UnknownSink141ca6a30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent141ca6a30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141ca6a30::BSTEventSource_Notify_2(const UnknownEvent141ca6a30* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141ca6a30

// @f4 0x141ca6d20
// BSTEventSource<enum BSTaskManagerWaitAction>::Notify   bstevent.h:207
namespace f4m_141ca6d30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141ca6d30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141ca6d30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141ca6d30;
class Unknown141ca6d30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141ca6d30 {
public:
    virtual ~UnknownSink141ca6d30();
    virtual int ProcessEvent(const UnknownEvent141ca6d30* event, Unknown141ca6d30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141ca6d30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141ca6d30*> sinks;
    BSTArray<UnknownSink141ca6d30*> pendingRegisters;
    BSTArray<UnknownSink141ca6d30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141ca6d30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141ca6d30::BSTEventSource_Notify(const UnknownEvent141ca6d30* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141ca6d30

// @f4 0x141ca70d0
// BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141ca70e0 {
struct TaggedRBNode_141ca70e0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141ca70e0* left;
    TaggedRBNode_141ca70e0* right;
    TaggedRBNode_141ca70e0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141ca70e0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141ca70e0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141ca70e0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_141ca70e0** rootPtr, TaggedRBNode_141ca70e0*& x, TaggedRBNode_141ca70e0*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_141ca70e0** rootPtr, TaggedRBNode_141ca70e0*& x, TaggedRBNode_141ca70e0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141ca70e0(TaggedRBNode_141ca70e0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141ca70e0** rootPtr = node->rootPtr;
    TaggedRBNode_141ca70e0* x;
    TaggedRBNode_141ca70e0* xParent;
    TaggedRBNode_141ca70e0* y = node;
    TaggedRBNode_141ca70e0* cx;
    TaggedRBNode_141ca70e0* cp;

    TaggedRBNode_141ca70e0* left = node->left;
    TaggedRBNode_141ca70e0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141ca70e0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141ca70e0

// @f4 0x141ca7270
// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ca7280 {
// Element type for this array of task-cycle event sinks.
template <class EventType>
class BSTEventSink;

class BSTaskManagerTaskCycleComleteEvent;

// Layout for BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>.
// The allocator block is at offset 0x00, the base element count at 0x10.
// src: PDB 1.10.155 class layout
struct BSTArray_EventSinkPtr {
    BSTArrayHeapAllocator allocator; // offset 0x00
    BSTArrayBase base;               // offset 0x10
};

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::RemoveFast
// src: PDB 1.10.155
void BSTArray_RemoveFast(BSTArray_EventSinkPtr *array,
                   unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int auiCount = aiHowMany;

    if (array->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = array->base.size - aiIndex - aiHowMany;

    array->base.MoveItems(array->allocator.data, aiIndex, array->base.size - auiCount, auiCount, 8u);
    array->base.size -= aiHowMany;
}
}   // namespace f4m_141ca7280

// @f4 0x141ca72d0
// BSTArray<BSTEventSink<enum BSTaskManagerWaitAction> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ca72e0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ca72e0

// @f4 0x141ca79c0
// BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1>::TryAdd   bstlocklessqueue.h:254
namespace f4m_141ca79d0 {
// src: PC_PDB_2019 0x141ca79d0

class IOTask;

typedef volatile long LongAtomic;

struct IOTaskQueue
{
    IOTask* m_data[512];                // 0x0000
    unsigned char m_pad1000[0x80];      // 0x1000
    volatile unsigned int m_start;      // 0x1080
    unsigned char m_pad1084[0x7c];      // 0x1084
    volatile unsigned int m_fetched;    // 0x1100
    unsigned char m_pad1104[0x7c];      // 0x1104
    volatile unsigned int m_end;        // 0x1180
};

bool BSTLocklessQueue_PtrMultiProdCons_TryAdd(IOTaskQueue* self, IOTask* apElement)
{
    unsigned int end = self->m_end;
    unsigned int newEnd = end + 1;

    for (;;)
    {
        if (((self->m_start ^ newEnd) & 0x1ff) == 0)
            return false;

        if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_end, (long)newEnd, (long)end) == end)
            break;

        end = self->m_end;
        newEnd = end + 1;
    }

    self->m_data[end & 0x1ff] = apElement;
    _mm_mfence();

    unsigned int fetched = self->m_fetched;
    if (self->m_data[fetched & 0x1ff] != 0)
    {
        do
        {
            if (self->m_fetched == self->m_end)
                break;
            if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_fetched, (long)(fetched + 1), (long)fetched) != fetched)
                break;
            fetched = self->m_fetched;
        } while (self->m_data[fetched & 0x1ff] != 0);
    }

    return true;
}
}   // namespace f4m_141ca79d0

// @f4 0x141ca7a80
// IOManagerThread::WaitExit   iomanager.cpp:157
namespace f4m_141ca7a90 {
struct WorkerCompletionFlag {
  volatile bool ready;
};

// src: reasoned wait for a worker completion flag with bounded active yielding.
void WaitForWorkerCompletion(const void *worker) {
  const uint8_t *data = static_cast<const uint8_t *>(worker);
  uint32_t attempts = 0;
  while (!reinterpret_cast<const WorkerCompletionFlag *>(data + 0xC8)->ready) {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
}
}   // namespace f4m_141ca7a90

// @f4 0x142af43d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af43e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af43e0

// @f4 0x142bfe380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfe390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfe390

// @f4 0x142bfe390
// `anonymous namespace'::`dynamic atexit destructor for 'fBSTaskTime''
namespace f4m_142bfe3a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14384dd38;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBSTaskTime:General" (the key of the setting at DAT_14384dd38)
void DestroyINISetting_fBSTaskTime_General()
{
	DAT_14384dd38 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14384dd38));
	Setting_dtor(&DAT_14384dd38);
}
}   // namespace f4m_142bfe3a0
