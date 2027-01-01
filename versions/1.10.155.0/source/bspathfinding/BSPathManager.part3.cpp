#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "BSNonReentrantSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1424a7a30
// PathManagerImpl::Pause   bspathmanager.cpp:1335
namespace f4m_1424a7a40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1424a7a40
{
    explicit BSAutoLock_1424a7a40(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_1424a7a40() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Worker_1424a7a40
{
    void PathManagerImpl_Pause() throw();
    void PathManagerImpl_RequestPause() throw();
    void PathManagerImpl_Update(void* arg) throw();

    char pad00[0x98];
    int state;              // 0x98
    char pad9c[0xb0 - 0x9c];
    BSSpinLock lock;        // 0xb0
};

struct Spinner_1424a7a40
{
    Spinner_1424a7a40() : count(0) {}
    void Yield()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

void Worker_1424a7a40::PathManagerImpl_Pause() throw()
{
    BSAutoLock_1424a7a40 guard(&lock);
    PathManagerImpl_RequestPause();
    Spinner_1424a7a40 spinner;
    while (state != 2)
    {
        PathManagerImpl_Update(0);
        spinner.Yield();
    }
}
}   // namespace f4m_1424a7a40

// @f4 0x1424a7b00
// PathManagerImpl::Resume   bspathmanager.cpp:1361
namespace f4m_1424a7b10 {
// Holds the spin lock for its scope.
struct BSAutoLock_1424a7b10
{
    explicit BSAutoLock_1424a7b10(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1424a7b10() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

void PathManagerImpl_Update(void* self, int arg) throw();

// Backs off while waiting: yields the time slice for the first 10000 spins, then sleeps 1 ms each time.
struct SpinWait_1424a7b10
{
    SpinWait_1424a7b10() throw() : spins(0) {}
    void Yield() throw()
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t spins;
};

struct Object_1424a7b10
{
    bool PathManagerImpl_Resume();

    char pad00[0x98];
    int state;         // 0x98
    char pad9c[0xb0 - 0x9c];
    BSSpinLock lock;            // 0xb0
    int refCount;               // 0xb8
};

bool Object_1424a7b10::PathManagerImpl_Resume()
{
    BSAutoLock_1424a7b10 guard(&lock);
    bool last = --refCount == 0;
    if (last)
    {
        switch (state)
        {
        case 1:
            state = 0;
            break;
        case 2:
            state = 3;
            break;
        }
        SpinWait_1424a7b10 wait;
        while (state != 0)
        {
            PathManagerImpl_Update(this, 0);
            wait.Yield();
        }
    }
    return last;
}
}   // namespace f4m_1424a7b10

// @f4 0x1424a7c20
// PathManagerImpl::CancelCurrentPathsAndPause   bspathmanager.cpp:1417
namespace f4m_1424a7c30 {
extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void* hEvent);
__declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
}

class BSPathingRequest;

void BSReadWriteLock_LockForWrite(BSReadWriteLock* self);   // LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self);   // UnlockWrite

template <class T>
struct BSAutoLockSpinPolicy {
    static void Lock(T& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange((long*)(&arLock.uiLock), 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    static void Unlock(T& arLock)
    {
        _mm_mfence();
        _InterlockedExchange((long*)(&arLock.uiLock), 0);
    }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { BSReadWriteLock_LockForWrite(&arLock); }
    static void Unlock(T& arLock) { BSReadWriteLock_UnlockWrite(&arLock); }
};

class PathingTaskData
{
public:
    ~PathingTaskData();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    void Process();
    unsigned int uiRefCount;
    PathingTaskData* pNext;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement((long*)(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement((long*)(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement((long*)(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue,
        Stop
    };
}

namespace
{
    struct ClearDataMapFunctor
    {
        BSContainer::ForEachResult operator()(BSPathingRequest* apRequest, const BSTSmartPointer<PathingTaskData>& aspData);
    };
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 BSTHashMap<BSPathingRequest *,BSTSmartPointer<PathingTaskData>> (BSTScatterTableBase layout)
class RequestDataMap
{
public:
    typedef BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTScatterTableDefaultKVStorage> Entry;

    template <class Functor>
    __forceinline void KillTable(Functor& aFunctor, bool abFreeMemory)
    {
        Entry* entry = pTable;
        if (entry)
        {
            for (unsigned remaining = uiSize; remaining--; ++entry)
            {
                if (entry->pNext)
                {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->~Entry();
                }
            }
            if (abFreeMemory)
            {
                MemoryManager::Instance().Deallocate(pTable, false);
                uiSize = 0;
                pTable = 0;
            }
        }
        else
            uiSize = 0;
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    unsigned __int64 uiHashPad;   // +00
    unsigned int uiPad08;         // +08
    unsigned int uiSize;          // +0C
    unsigned int uiFree;          // +10
    unsigned int uiLastFree;      // +14
    Entry* pTerminator;           // +18
    unsigned __int64 uiAllocPad;  // +20
    Entry* pTable;                // +28
};

namespace
{
    struct PathManagerServer
    {
        // BSThread base (0x00-0x50)
        void* pThreadVtbl;              // 0x00
        void* pCSDebugInfo;             // 0x08 (CRITICAL_SECTION)
        long lCSLockCount;              // 0x10
        long lCSRecursionCount;         // 0x14
        void* hCSOwningThread;          // 0x18
        void* hCSLockSemaphore;         // 0x20
        unsigned __int64 uiCSSpinCount; // 0x28
        void* hThread;                  // 0x30
        void* hMainThread;              // 0x38
        unsigned int uiThreadID;        // 0x40
        unsigned int uiMainThreadID;    // 0x44
        bool bInitialized;              // 0x48
        PathingTaskData* pTaskHead;
        PathingTaskData** ppTaskTail;
        void* hWakeEvent;           // 0x60
        void* hCompletionEvent;     // 0x68
        BSNonReentrantSpinLock kTaskLock;
        bool bAttachOpen;           // 0x74

        void WaitForCompletion(bool abPoll)
        {
            if (abPoll)
            {
                BSTSmartPointer<PathingTaskData> spTask;
                bool bHasTask;
                do
                {
                    {
                        BSAutoLock<BSNonReentrantSpinLock, BSAutoLockSpinPolicy> kLocker(kTaskLock);
                        PathingTaskData* pTask = pTaskHead;
                        bHasTask = pTask != 0;
                        spTask = pTask;
                        if (bHasTask)
                        {
                            _InterlockedDecrement((long*)(&pTask->uiRefCount));
                            if (pTask->pNext)
                            {
                                pTaskHead = pTask->pNext;
                            }
                            else
                            {
                                pTaskHead = 0;
                                ppTaskTail = &pTaskHead;
                            }
                        }
                    }
                    if (bHasTask)
                        spTask->Process();
                } while (bHasTask);
            }
            else
            {
                WaitForSingleObjectEx(hCompletionEvent, 0xFFFFFFFF, 0);
            }
        }
        void OpenAttach()
        {
            if (!bAttachOpen)
            {
                ResetEvent(hCompletionEvent);
                bAttachOpen = true;
            }
        }
    };
}

// BSTArray<PathManagerMessage,BSTArrayHeapAllocator> (0x18)
struct PathManagerMessageArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256> (0x2D00, 128-byte aligned)
struct __declspec(align(128)) PathQueue
{
    void* pQueueVtbl;                   // 0x00
    BSSpinLock kQueueLock;              // 0x08
    char cQueueBuffer[0x2D00 - 0x20];   // 0x10, the static queue storage
    unsigned int uiNumEntries;          // 0x2CF0
    unsigned int uiPushIndex;           // 0x2CF4
    unsigned int uiPopIndex;            // 0x2CF8
};

class PathManagerImpl
{
public:
    enum PATH_MANAGER_STATE
    {
        RUNNING,
        PAUSE_REQUESTED,
        PAUSED
    };

    void CancelCurrentPathsAndPause() throw();

private:
    void ProcessTaskletMessages();

    PathManagerServer Server;                 // 0x00
    BSSpinLock TaskletsCompleteQueueLock;     // 0x78
    PathManagerMessageArray TaskletsCompleteQueue;// 0x80
    PATH_MANAGER_STATE eState;                // 0x98
    unsigned int iPauseRetryCount;            // 0x9C
    BSSpinLock TaskCountLock;                 // 0xA0
    unsigned int iCurrentTaskCount;           // 0xA8
    bool bCancelPaths;                        // 0xAC
    BSSpinLock UpdateSpinLock;                // 0xB0
    unsigned int uiRequestPauseCount;         // 0xB8
    PathQueue PathsToDraw;                    // 0x100
    PathQueue PathsToRemove;                  // 0x2E00
    BSReadWriteLock RequestDataMapLock;       // 0x5B00
    RequestDataMap RequestToTaskletDataMap;   // 0x5B08
};

// src: PC_PDB_2019 0x1424a7c30
void PathManagerImpl::CancelCurrentPathsAndPause() throw()
{
    BSAutoLock<BSSpinLock> kUpdateLock(UpdateSpinLock);

    Server.bAttachOpen = false;
    SetEvent(Server.hWakeEvent);
    bCancelPaths = true;
    Server.WaitForCompletion(false);
    ProcessTaskletMessages();

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kMapLock(RequestDataMapLock);
        ClearDataMapFunctor kFunctor;
        RequestToTaskletDataMap.KillTable(kFunctor, false);
    }

    ++uiRequestPauseCount;
    eState = PAUSE_REQUESTED;
    struct RetryBox { unsigned int v; } retryBox; retryBox.v = 0;
    TaskCountLock.Lock();
    while (iCurrentTaskCount > 0)
    {
        TaskCountLock.Unlock();
        if (retryBox.v < 10000)
        {
            ++retryBox.v;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
        BSSpinLock& rTaskLock = TaskCountLock;
        unsigned int uiThread = GetCurrentThreadId();
        if (rTaskLock.owningThread == uiThread)
        {
            _InterlockedIncrement((long*)(&rTaskLock.lockCount));
        }
        else
        {
            struct SpinBox { unsigned int v; } spinBox; spinBox.v = 0;
            while (_InterlockedCompareExchange((long*)(&rTaskLock.lockCount), 1, 0) != 0)
            {
                if (spinBox.v < 10000)
                {
                    ++spinBox.v;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
            rTaskLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    eState = PAUSED;
    TaskCountLock.Unlock();

    bCancelPaths = false;
    Server.OpenAttach();
}
}   // namespace f4m_1424a7c30
