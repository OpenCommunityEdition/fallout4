#include "f4_common.h"
#include <intrin.h>
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <string.h>
#include "BSTArray.h"
#include <windows.h>
#include <emmintrin.h>
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141ca2810
// IOManager::ProcessQueue::RemoveAll   iomanager.cpp:684
namespace f4m_141ca2820 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

class IOTask {
public:
  virtual ~IOTask();
  char taskData[0x28];
  volatile long iRefCount;
  void DecRef() {
    unsigned int uiNewCount = _InterlockedDecrement(&iRefCount);
    if (uiNewCount == 0)
      delete this;
  }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons {
public:
  T *Next();
  char queueData[0x1200];
};
}  // namespace BSTLocklessQueue

class IOManager {
public:
  struct ProcessQueue {
    BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void *pMemoryRoot;
    IOTask **TaskA;
    unsigned int *LinkA;
    BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize;
    unsigned int uiTableAlloc;
    volatile unsigned int uiCount;
    void RemoveAll();
  };
};

// src: PC_PDB_2019 0x141ca2820
void IOManager::ProcessQueue::RemoveAll() {
  while (uiCount) {
    {
      QueueGuard guard(Lock);
      for (unsigned int i = 0; i < 6; ++i) {
        unsigned int uiIndex = IndexQueueA[i][0];
        while (uiIndex != 0xffffffff) {
          unsigned int uiCurrent = uiIndex;
          uiIndex = LinkA[uiCurrent];
          IOTask *pTask = TaskA[uiCurrent];
          if (pTask) {
            TaskA[uiCurrent] = 0;
            pTask->DecRef();
          }
          _InterlockedDecrement((long *)&uiCount);
        }
        IndexQueueA[i][0] = 0xffffffff;
        IndexQueueA[i][1] = 0xffffffff;
      }
      IndexQueueA[6][0] = 0xffffffff;
      IndexQueueA[6][1] = 0xffffffff;
      uiTableAlloc = 0;
    }
    for (IOTask *pTask = AddQueue.Next(); pTask; pTask = AddQueue.Next()) {
      pTask->DecRef();
      _InterlockedDecrement((long *)&uiCount);
    }
  }
}
}   // namespace f4m_141ca2820

// @f4 0x141ca2a30
// IOManager::ProcessQueue::ConsumeAdds   iomanager.cpp:580
namespace f4m_141ca2a40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca2a40 (function name)
// src: PDB 1.10.155 0x141ca2a40 (function name, parameters)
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

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_FILE_DBOVERHEAD = 14
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the class, from its static member)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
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
    BS_TASK_STATE GetState() const { return eState; }
    bool GetTaskCanceled() const { return eState == BS_TASK_STATE_CANCELED; }
    bool SwitchState(BS_TASK_STATE aCurrentState, BS_TASK_STATE aNewState)
    {
        return _InterlockedCompareExchange((long*)&eState, (long)aNewState, (long)aCurrentState) == (long)aCurrentState;
    }
    unsigned char GetPriority() const { return (unsigned char)(iKey >> 56); }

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
// the copy assignment, the conversion and the dereference, members at their offsets, the size, 0x8)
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

    operator T0*() const { return m_pObject; }
    T0* operator->() const { return m_pObject; }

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

// src: PDB 1.10.155 (class from its instance BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1>, member Next; template
// parameter names (T0, I0, I1) are ours; the size, 0x1200)
class BSTLocklessQueue
{
public:
    template <class T0, unsigned int I0, unsigned int I1>
    class PtrMultiProdCons
    {
    public:
        T0* Next();

        unsigned char unknown000[0x1200];
    };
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

        BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;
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
    bool UpdateQueue();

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
    unsigned int (*pGetExternalCountCallback)(void);
    void (*pUpdateQueueCallback)(void);
    bool (*pUpdateSecondaryQueueCallback)(void);
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(void);
    void (*pPauseCallback)(void);
    void (*pResumeCallback)(void);
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};




// src: PC_PDB_2019 0x141ca2a40
void IOManager::ProcessQueue::ConsumeAdds()
{
    while (IOTask* pTask = AddQueue.Next())
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(Lock);
        unsigned int uiQueueIndex = pTask->GetPriority(); // the task's queue index, read again after the queue pops and the table growth below (the PDB lists no such local)
        unsigned int uiIndex = PopIndexQueue(uiAvailQueueIndexC);
        if (uiIndex == 0xffffffff)
        {
            uiIndex = uiTableAlloc;
            if (uiIndex != uiTableSize)
            {
                uiTableAlloc = uiIndex + 1;
            }
            else
            {
                AutoMemContext memContext(MC_FILE_DBOVERHEAD, false, __FILE__, __LINE__);
                unsigned int uiNewTableSize = uiTableSize ? uiTableSize * 2 : 512;
                void* pNewMemoryRoot =
                    MemoryManager::Instance().Allocate(uiNewTableSize * (sizeof(IOTask*) + sizeof(unsigned int)), 0, false);
                unsigned int* pNewLinkA =
                    reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pNewMemoryRoot) + uiNewTableSize * sizeof(IOTask*));
                if (pMemoryRoot)
                {
                    unsigned int uiTaskBytes = uiTableSize * sizeof(IOTask*); // Q14: the stored task table's byte size, kept for the bytes (679 B with it and the link size, 680 B without both; the PDB lists no such local)
                    unsigned int uiLinkBytes = uiTableSize * sizeof(unsigned int); // Q14: the stored link table's byte size, kept for the bytes (679 B with it and the task size, 680 B without both; the PDB lists no such local)
                    memcpy_s(pNewMemoryRoot, uiTaskBytes, TaskA, uiTaskBytes);
                    memcpy_s(pNewLinkA, uiLinkBytes, LinkA, uiLinkBytes);
                    void* pOldMemoryRoot = pMemoryRoot; // Q14: the old memory root handed to the deallocation, kept for the bytes (679 B with it, 676 B without; the PDB lists no such local)
                    MemoryManager::Instance().Deallocate(pOldMemoryRoot, false);
                }
                uiIndex = uiTableSize;
                LinkA = pNewLinkA;
                pMemoryRoot = pNewMemoryRoot;
                TaskA = static_cast<IOTask**>(pNewMemoryRoot);
                uiTableSize = uiNewTableSize;
                uiTableAlloc = uiIndex + 1;
            }
        }
        PushIndexQueue(uiQueueIndex, uiIndex);
        TaskA[uiIndex] = pTask;
    }
}
}   // namespace f4m_141ca2a40

// @f4 0x141ca2ce0
// IOManager::IOManager   iomanager.cpp:760
namespace f4m_141ca2cf0 {
struct CRITICAL_SECTION {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread, *lockSemaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
InitializeCriticalSection(CRITICAL_SECTION *);
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
inline void *allocate(size_t size, unsigned align, bool aligned) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, size, align, aligned);
}
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct IOArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  IOArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
template <class Event> struct BSTEventSource {
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } lock;
  IOArray sinks, pendingAdd, pendingRemove;
  bool notifying;
  BSTEventSource() : lock(), notifying(false) {}
};
enum BSTaskManagerWaitAction { Wait };
struct BSTaskManagerTaskCycleComleteEvent;
template <class T> class BSTAtomicValue {
public:
  T Value;
  BSTAtomicValue(T initial) : Value(initial) {}
};
struct IOManagerThread;
extern bool BSThread_Initialize(IOManagerThread *, int, const char *);
extern void BSResource_IEntryDB_SetPrimaryLoadingThreadID(unsigned);
typedef void (*RequestQueuedCB)();
extern RequestQueuedCB BSResource_IEntryDB_SetRequestQueuedCB(RequestQueuedCB);
struct SystemTaskLock {
  CRITICAL_SECTION lock;
  SystemTaskLock() { InitializeCriticalSection(&lock); }
};
class IOManager : BSTEventSource<BSTaskManagerWaitAction>,
                  BSTEventSource<BSTaskManagerTaskCycleComleteEvent> {
public:
  virtual ~IOManager();
  IOManager();
  static void OnRequestQueuedCB();
  struct ProcessQueue {
    char state[0x1280];
    ProcessQueue();
  };
  char queueAlignment[0x48];
  ProcessQueue PostProcessQueue;
  IOArray ResourceDBA;
  SystemTaskLock SystemTaskProt;
  IOManagerThread *pThread;
  volatile int *pBucketCounts;
  void *pSchedRoot, *pSchedLowest, *pSystemTasks, *pGetExternalCountCallback,
      *pUpdateQueueCallback, *pUpdateSecondaryQueueCallback,
      *pLoadQueuedPriorityCallback, *pLoadQueuedPriorityStartedCallback,
      *pPauseCallback, *pResumeCallback;
  unsigned iIOManagerThreadID, eLoadingQueuedPriority;
  const unsigned uiNumTaskBuckets;
  volatile unsigned uiBucketCountTotal, uiQueuedCount;
  BSTAtomicValue<unsigned> Ctrl;
  bool bTasksPaused;
};
struct IOManagerThread {
  char threadState[0x40];
  unsigned threadID;
  char processState[0x100 - 0x44];
  IOManagerThread(IOManager *);
  static void *operator new(size_t size) throw() {
    return allocate(size, 0x40, true);
  }
};
inline void *operator new[](size_t size) throw() {
  return allocate(size, 0, false);
}
// src: PC_PDB_2019 0x141ca2cf0
IOManager::IOManager()
    : pThread(0), pBucketCounts(0), pSchedRoot(0), pSchedLowest(0),
      pSystemTasks(0), pGetExternalCountCallback(0), pUpdateQueueCallback(0),
      pUpdateSecondaryQueueCallback(0), pLoadQueuedPriorityCallback(0),
      pPauseCallback(0), pResumeCallback(0), eLoadingQueuedPriority(6),
      uiNumTaskBuckets(30), uiBucketCountTotal(0), uiQueuedCount(0), Ctrl(0),
      bTasksPaused(false) {
  pBucketCounts = new int[uiNumTaskBuckets];
  memset(const_cast<int *>(pBucketCounts), 0, uiNumTaskBuckets * sizeof(int));
  pThread = new IOManagerThread(this);
  BSThread_Initialize(pThread, 0x40000, "IOManager");
  iIOManagerThreadID = pThread->threadID;
  BSResource_IEntryDB_SetPrimaryLoadingThreadID(iIOManagerThreadID);
  BSResource_IEntryDB_SetRequestQueuedCB(OnRequestQueuedCB);
}
}   // namespace f4m_141ca2cf0

// @f4 0x141ca3070
// IOManager::Shutdown   iomanager.cpp:790
namespace f4m_141ca3080 {
// src: PC_PDB_2019 0x141ca3080

struct BSCriticalSection {
    void Lock() throw() { EnterCriticalSection(&cs); }
    void Unlock() throw() { LeaveCriticalSection(&cs); }

    CRITICAL_SECTION cs;
};

class BSThread {
public:
    void Close() throw();

    uint8_t pad00[0x40];
    uint32_t uiThreadID;
};

class BSTaskThread : public BSThread {
public:
    bool Resume() throw();

    uint8_t pad44[0x44];
    HANDLE hEvent;
    bool bShutdownRequested;
    uint8_t pad91[0x37];
    volatile bool bShutdownComplete;
};

class IOManagerThread : public BSTaskThread {
};

class IOSystemTask {
public:
    virtual ~IOSystemTask() throw();

    volatile long uiRefCount;
    uint32_t pad0C;
    IOSystemTask* pPrev;
    IOSystemTask* pNext;
};

extern uint32_t DAT_145fff084;

class IOManager {
public:
    void Shutdown();

    uint8_t pad00[0x1398];
    BSCriticalSection SystemTaskProt;
    IOManagerThread* pThread;
    uint8_t pad13C8[0x18];
    IOSystemTask* pSystemTasks;
};

void IOManager::Shutdown() {
    pThread->bShutdownRequested = true;
    pThread->Resume();

    IOManagerThread* thread = pThread;
    if (GetCurrentThreadId() != thread->uiThreadID) {
        SetEvent(thread->hEvent);
    }

    IOManagerThread* waitThread = pThread;
    uint32_t spinCount = 0;
    while (!waitThread->bShutdownComplete) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    pThread->Close();
    DAT_145fff084 = 1;

    BSAutoLock<BSCriticalSection> outerLock(SystemTaskProt);
    while (pSystemTasks) {
        IOSystemTask* task = pSystemTasks;
        BSAutoLock<BSCriticalSection> innerLock(SystemTaskProt);
        pSystemTasks = 0;
        task->pNext = 0;
        task->pPrev = 0;
        if (_InterlockedDecrement(&task->uiRefCount) == 0) {
            delete task;
        }
    }
}
}   // namespace f4m_141ca3080

// @f4 0x141ca3410
// IOManager::CancelTask   iomanager.cpp:1055
namespace f4m_141ca3420 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

enum BS_TASK_STATE {};
enum BSTaskManagerWaitAction : int {};
class IOManager;
class IOTask {
public:
  virtual ~IOTask();
  virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
  virtual bool Process();
  virtual void Reserved3();
  virtual void Cancel(BS_TASK_STATE aeState, void *apTaskOwner);
  unsigned __int64 iKey;
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  volatile long iRefCount;
  BS_TASK_STATE eState;
  void DecRef() {
    unsigned count = _InterlockedDecrement(&iRefCount);
    if (count == 0)
      delete this;
  }
};
struct TaskPtr {
  IOTask *ptr;
  TaskPtr(IOTask *task) : ptr(task) {
    if (task)
      _InterlockedIncrement(&task->iRefCount);
  }
  ~TaskPtr() {
    if (ptr)
      ptr->DecRef();
  }
};

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

extern bool BSTaskThread_sDoPauseSleep;
extern void BSTEventSource_Notify(void *self, const void *arEvent);
extern bool IOManager_UnscheduleTask(IOManager *self, IOTask *apTask);

class IOManager {
public:
  char managerHeader[8];
  char eventSource[0x13c0];
  volatile long *pBucketCounts;
  char scheduleState[0x5c];
  volatile long uiBucketCountTotal;
  volatile long uiQueuedCount;
  void CancelTask(IOTask *apTask, void *apTaskOwner);
  bool UnscheduleTask(IOTask *apTask) { return IOManager_UnscheduleTask(this, apTask); }
};

// src: PC_PDB_2019 0x141ca3420
void IOManager::CancelTask(IOTask *apTask, void *apTaskOwner) {
  TaskPtr spTask(apTask);
  SpinWait spin;
  BSTaskThread_sDoPauseSleep = false;
  for (;;) {
    BS_TASK_STATE state = apTask->eState;
    switch (state) {
    case 0:
      if (_InterlockedCompareExchange(reinterpret_cast<long *>(&apTask->eState), 6, state) != state)
        continue;
      apTask->Cancel(state, apTaskOwner);
      break;
    case 1:
      if (_InterlockedCompareExchange(reinterpret_cast<long *>(&apTask->eState), 6, state) != state)
        continue;
      if (UnscheduleTask(apTask)) {
        unsigned bucket = (unsigned)(apTask->iKey >> 56) * 5 + (unsigned char)(apTask->iKey >> 48);
        _InterlockedDecrement(&pBucketCounts[bucket]);
        _InterlockedDecrement(&uiBucketCountTotal);
        _InterlockedDecrement(&uiQueuedCount);
      }
      apTask->Cancel(state, apTaskOwner);
      break;
    case 2:
    case 3:
    case 4: {
      BSTaskManagerWaitAction action = static_cast<BSTaskManagerWaitAction>(0);
      BSTEventSource_Notify(eventSource, &action);
      spin.wait();
      continue;
    }
    case 5:
      if (_InterlockedCompareExchange(reinterpret_cast<long *>(&apTask->eState), 6, state) != state)
        continue;
      apTask->Cancel(state, apTaskOwner);
      break;
    case 6:
    case 7:
      return;
    }
    break;
  }
}
}   // namespace f4m_141ca3420

// @f4 0x141ca3590
// IOManager::TryCancelTask   iomanager.cpp:1119
namespace f4m_141ca35a0 {
// src: reasoned name (what a waiting task manager asks its listeners to do; 0 = keep waiting)
enum BSTaskManagerWaitAction
{
    BS_TASK_MANAGER_WAIT_ACTION_NONE = 0
};

struct BSTaskManagerTaskCycleComleteEvent;

// src: reasoned name (the task states the cancel switch tells apart)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_ACTIVE = 2,
    BS_TASK_STATE_POSTPROCESSING = 3,
    BS_TASK_STATE_COMPLETED = 4,
    BS_TASK_STATE_MOVED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_FAILED = 7
};

// src: PC_PDB_2019 (BSTEventSource<enum BSTaskManagerWaitAction>; the shared BSTEventSource.h layout, plus the
// Notify member the shared header does not declare)
template<>
class BSTEventSource<BSTaskManagerWaitAction>
{
public:
    void Notify(const BSTaskManagerWaitAction& arEvent);

    BSSpinLock mLock;   // 0x0
    BSTArray<BSTEventSink<BSTaskManagerWaitAction> *,BSTArrayHeapAllocator> pSinksA;   // 0x8
    BSTArray<BSTEventSink<BSTaskManagerWaitAction> *,BSTArrayHeapAllocator> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink<BSTaskManagerWaitAction> *,BSTArrayHeapAllocator> pPendingUnregistersA;   // 0x38
    unsigned char cNotifying;   // 0x50
};

// src: PC_PDB_2019 (IOTask, 0x40)
class IOTask
{
public:
    virtual ~IOTask();                                                    // 0x00
    virtual void IOTask_GetDescription();                                         // 0x08
    virtual void IOTask_Run();                                         // 0x10
    virtual void DoTask() = 0;                                            // 0x18 (pure in IOTask)
    virtual void Cancel(BS_TASK_STATE aeState, void* apOwner);            // 0x20 src: reasoned name (0x141ca4c90)

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&iRefCount) == 0)
            delete this;
    }

    // src: reasoned name (state change only from the expected state)
    bool TrySetState(BS_TASK_STATE aeFrom, BS_TASK_STATE aeTo)
    {
        return _InterlockedCompareExchange((long*)&eState, aeTo, aeFrom) == aeFrom;
    }

    // src: reasoned name (the key's top byte is the priority, the next byte the bucket within it)
    unsigned int GetPriority() const { return static_cast<unsigned int>(iKey >> 56); }
    unsigned char GetSubPriority() const { return static_cast<unsigned char>(iKey >> 48); }

    unsigned __int64 iKey;            // 0x08
    IOTask* pLeft;                    // 0x10
    IOTask* pRight;                   // 0x18
    IOTask** ppRoot;                  // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    volatile int iRefCount;           // 0x30
    BS_TASK_STATE eState;             // 0x34
    const bool bPausable;             // 0x38
};

// src: reasoned name (NiPointer<IOTask>, as the map's IOManager::ProcessQueue::Pop names it)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 (IOManager, 0x1480; only the fields read here are spelled out)
class IOManager : public BSTEventSource<BSTaskManagerWaitAction>
{
public:
    virtual ~IOManager();

    bool TryCancelTask(IOTask* apTask, void* apTaskOwner);

private:
    bool UnscheduleTask(IOTask* apTask);

    char cUnk060[0x13c8 - 0x60];      // 0x60 the second event source, the queues, the resource archives
    volatile int* pBucketCounts;      // 0x13c8
    char cUnk13d0[0x142c - 0x13d0];   // 0x13d0
    volatile unsigned int uiBucketCountTotal;   // 0x142c
    volatile unsigned int uiQueuedCount;        // 0x1430
};

// src: PC_PDB_2019 0x141ca35a0
bool IOManager::TryCancelTask(IOTask* apTask, void* apTaskOwner)
{
    bool bResult = false;
    bool bDone = false;
    while (!bDone)
    {
        switch (apTask->eState)
        {
        case BS_TASK_STATE_PENDING:
            if (apTask->TrySetState(BS_TASK_STATE_PENDING, BS_TASK_STATE_CANCELED))
            {
                apTask->Cancel(BS_TASK_STATE_PENDING, apTaskOwner);
                bResult = true;
                bDone = true;
            }
            break;
        case BS_TASK_STATE_QUEUED:
            if (apTask->TrySetState(BS_TASK_STATE_QUEUED, BS_TASK_STATE_CANCELED))
            {
                {   // Q14: the reference is held in its own scope; the result is set after it is released
                    NiPointer<IOTask> spTask(apTask);
                    if (UnscheduleTask(apTask))
                    {
                        _InterlockedDecrement((long*)&pBucketCounts[apTask->GetPriority() * 5 + apTask->GetSubPriority()]);
                        _InterlockedDecrement((long*)&uiBucketCountTotal);
                        _InterlockedDecrement((long*)&uiQueuedCount);
                    }
                    apTask->Cancel(BS_TASK_STATE_QUEUED, apTaskOwner);
                }
                bResult = true;
                bDone = true;
            }
            break;
        case BS_TASK_STATE_ACTIVE:
            {
                BSTaskManagerWaitAction eAction = BS_TASK_MANAGER_WAIT_ACTION_NONE;
                BSTEventSource<BSTaskManagerWaitAction>::Notify(eAction);
                Sleep(0);
            }
            break;
        case BS_TASK_STATE_MOVED:
            if (apTask->TrySetState(BS_TASK_STATE_MOVED, BS_TASK_STATE_CANCELED))
            {
                apTask->Cancel(BS_TASK_STATE_MOVED, apTaskOwner);
                bResult = true;
                bDone = true;
            }
            break;
        case BS_TASK_STATE_POSTPROCESSING:
        case BS_TASK_STATE_COMPLETED:
        case BS_TASK_STATE_FAILED:
            bResult = false;
            bDone = true;
            break;
        case BS_TASK_STATE_CANCELED:   // Q14: listed after the finished states (this case order gives the game's block layout)
            bResult = true;
            bDone = true;
            break;
        default:
            bDone = true;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141ca35a0

// @f4 0x141ca37c0
// IOManager::UpdateQueue   iomanager.cpp:1406
namespace f4m_141ca37d0 {
// src: PC_PDB_2019 0x141ca37d0

enum MEM_CONTEXT
{
    MC_FILE_DBOVERHEAD = 14
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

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

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7
};

class IOTask
{
public:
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

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }
    BS_TASK_STATE GetState() const { return eState; }
    bool GetTaskCanceled() const { return eState == BS_TASK_STATE_CANCELED; }
    bool SwitchState(BS_TASK_STATE aCurrentState, BS_TASK_STATE aNewState)
    {
        return _InterlockedCompareExchange((long*)&eState, (long)aNewState, (long)aCurrentState) == (long)aCurrentState;
    }

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;
typedef CRITICAL_SECTION BSCriticalSection;

class IOManager
    : public BSTEventSource<enum BSTaskManagerWaitAction>
    , public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    class __declspec(align(128)) ProcessQueue
    {
    public:
        void Pop(NiPointer<IOTask>& aspTask);
    private:
        void ConsumeAdds();
    public:
        IOTask* pRingBuffer[512];
        __declspec(align(128)) unsigned int uiStart;
        __declspec(align(128)) unsigned int uiEnd;
        __declspec(align(128)) unsigned int uiAlloc;
        __declspec(align(128)) unsigned int uiCommit;
        __declspec(align(128)) unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        unsigned int uiCount;
    };

    virtual ~IOManager();
    bool UpdateQueue();

    ProcessQueue PostProcessQueue;
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;
    BSCriticalSection SystemTaskProt;
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned int (*pGetExternalCountCallback)(void);
    void (*pUpdateQueueCallback)(void);
    bool (*pUpdateSecondaryQueueCallback)(void);
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(void);
    void (*pPauseCallback)(void);
    void (*pResumeCallback)(void);
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    volatile long Ctrl;
    bool bTasksPaused;
};

// @f4-second-body 0x141ca2690
void IOManager::ProcessQueue::Pop(NiPointer<IOTask>& aspTask)
{
    IOTask* pTask = 0;
    ConsumeAdds();
    for (unsigned int uiQueue = 0; uiQueue < 6 && !pTask; ++uiQueue)
    {
        BSNonReentrantSpinLock* pLock = &Lock;
        unsigned int uiSpin = 0;
        while (_InterlockedCompareExchange((long*)&pLock->uiLock, 1, 0) != 0)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        unsigned int uiIndex = IndexQueueA[uiQueue][0];
        if (uiIndex != 0xffffffff)
        {
            unsigned int uiNext = LinkA[uiIndex];
            if (uiNext == 0xffffffff)
                IndexQueueA[uiQueue][1] = uiNext;
            IndexQueueA[uiQueue][0] = uiNext;

            unsigned int uiTail = IndexQueueA[6][1];
            if (uiTail == 0xffffffff)
                IndexQueueA[6][0] = uiIndex;
            else
                LinkA[uiTail] = uiIndex;
            IndexQueueA[6][1] = uiIndex;
            LinkA[uiIndex] = 0xffffffff;

            pTask = TaskA[uiIndex];
            TaskA[uiIndex] = 0;
        }

        if (pLock)
        {
            _mm_mfence();
            _InterlockedExchange((long*)&pLock->uiLock, 0);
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

extern SettingT<INISettingCollection> iPostProcessMilliseconds;
extern SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority;
extern volatile long bupdating;
extern float BSPrecisionTimer_fFrequencyMS;

// src: PC_PDB_2019 0x141ca37d0
bool IOManager::UpdateQueue()
{
    AutoMemContext memContext(MC_FILE_DBOVERHEAD, false, __FILE__, __LINE__);
    bool bResult = true;
    if (_InterlockedCompareExchange(&bupdating, 1, 0) == 0)
    {
        unsigned int uiTime = (eLoadingQueuedPriority == IO_TASK_PRIORITY_COUNT)
            ? iPostProcessMilliseconds.uValue.u
            : iPostProcessMillisecondsLoadingQueuedPriority.uValue.u;
        __int64 iStartTime = BSPrecisionTimer::GetTimer();
        __int64 iTimeout = (__int64)(uiTime * BSPrecisionTimer_fFrequencyMS);
        if (pUpdateSecondaryQueueCallback)
        {
            bResult = pUpdateSecondaryQueueCallback();
        }

        NiPointer<IOTask> sptask;
        PostProcessQueue.Pop(sptask);
        while (sptask)
        {
            BS_TASK_STATE eState = sptask->GetState();
            if (eState != BS_TASK_STATE_CANCELED && sptask->SwitchState(eState, BS_TASK_STATE_POST_PROCESSING))
            {
                sptask->PostProcess();
                sptask->SwitchState(BS_TASK_STATE_POST_PROCESSING, BS_TASK_STATE_COMPLETED);
            }
            else
            {
                sptask = 0;
            }
            if (pUpdateQueueCallback)
            {
                pUpdateQueueCallback();
            }
            if (BSPrecisionTimer::GetTimer() - iStartTime > iTimeout)
            {
                sptask = 0;
            }
            else
            {
                PostProcessQueue.Pop(sptask);
            }
        }

        bupdating = 0;
    }
    return bResult;
}
}   // namespace f4m_141ca37d0

// @f4 0x141ca3d10
// IOManager::RequeuePrioritiesToNewPriority   iomanager.cpp:1269
namespace f4m_141ca3d20 {
enum IO_TASK_PRIORITY : int { IO_PRIORITY_DEFAULT = 0 };
class IOTask {
public:
    virtual ~IOTask();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void SetPriority(IO_TASK_PRIORITY priority);
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    long iRefCount;
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }
};
template<class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) {
        if (other.ptr) other.ptr->IncRefCount();
        ptr = other.ptr;
    }
    ~NiPointer() {
        if (ptr) ptr->DecRefCount();
    }
};
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};


typedef NiPointer<IOTask> TaskPtr;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class IOManager;
class BSTaskThread;
extern bool BSTaskThread_sDoPauseSleep;
extern void BSTEventSource_Notify(void *self, void * arEvent);
extern bool BSTaskThread_Pause(BSTaskThread *self);
extern void BSResource_IEntryDB_MergePrioritiesFromTo(void *self, unsigned int auiFrom, unsigned int auiTo);
extern bool BSTaskThread_Resume(BSTaskThread *self);
class IOManager {
public:
    struct DBEntry { void *pDB; char resourceState[0x10]; };
    char managerHeader[8];
    char eventSource[0x1378];
    BSTArray<DBEntry> ResourceDBA;
    char SystemTaskProt[0x28];
    BSTaskThread *pThread;
    char bucketState[8];
    IOTask *pSchedRoot;
    char scheduleState[0x38];
    void (*pPauseCallback)();
    void (*pResumeCallback)();
    char queueState[0x14];
    volatile long Ctrl;
    bool bTasksPaused;
    void GetFirstGreaterEqual(TaskPtr &out, unsigned __int64 key) {
        long prior = Ctrl;
        unsigned retries = 0;
        for (;;) {
            long expected = prior & 0x7fffffff;
            prior = _InterlockedCompareExchange(&Ctrl, expected + 1, expected);
            if (prior == expected) break;
            if (retries < 10000) { ++retries; Sleep(0); } else Sleep(1);
        }
        IOTask *best = 0;
        unsigned __int64 bestKey = 0x07ffffffffffffffULL;
        for (IOTask *node = pSchedRoot; node && bestKey != key;) {
            if (node->iKey >= key && node->iKey < bestKey) {
                bestKey = node->iKey;
                best = node;
            }
            if (key < node->iKey)
                node = node->pLeft;
            else if (key > node->iKey)
                node = node->pRight;
        }
        IOTask *old = out.ptr;
        if (old != best) {
            if (best) _InterlockedIncrement(&best->iRefCount);
            out.ptr = best;
            if (old) old->DecRefCount();
        }
        _InterlockedDecrement(&Ctrl);
    }
    void RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
};

// src: PC_PDB_2019 0x141ca3d20
void IOManager::RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority) {
    if (aeOldPriority <= aeNewPriority)
        return;
    int pause = 2;
    BSTEventSource_Notify(eventSource, &pause);
    BSTaskThread_sDoPauseSleep = false;
    if (!BSTaskThread_Pause(pThread)) {
        if (pPauseCallback)
            pPauseCallback();
        bTasksPaused = true;
    }
    unsigned __int64 key = static_cast<unsigned __int64>(aeNewPriority + 1) << 56;
    TaskPtr sptask;
    GetFirstGreaterEqual(sptask, key);
    while (sptask.ptr && static_cast<int>(sptask.ptr->iKey >> 56) <= aeOldPriority) {
        sptask.ptr->SetPriority(aeNewPriority);
        TaskPtr previous = sptask;
        GetFirstGreaterEqual(sptask, key);
        if (sptask.ptr == previous.ptr) {
            key = sptask.ptr->iKey + 1;
            GetFirstGreaterEqual(sptask, key);
        }
    }
    for (DBEntry &entry : ResourceDBA)
        BSResource_IEntryDB_MergePrioritiesFromTo(entry.pDB, aeOldPriority, aeNewPriority);
    if (BSTaskThread_Resume(pThread)) {
        if (pResumeCallback)
            pResumeCallback();
        bTasksPaused = false;
    }
    int resume = 3;
    BSTEventSource_Notify(eventSource, &resume);
}
}   // namespace f4m_141ca3d20

// @f4 0x141ca3f00
// IOManager::CancelAllTasks   iomanager.cpp:1538
namespace f4m_141ca3f10 {
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_0,
    IO_TASK_PRIORITY_1,
    IO_TASK_PRIORITY_2,
    IO_TASK_PRIORITY_3,
    IO_TASK_PRIORITY_4,
    IO_TASK_PRIORITY_5,
    IO_TASK_PRIORITY_6
};

enum BSTaskManagerWaitAction
{
    kWaitAction_0,
    kWaitAction_1,
    kWaitAction_2,
    kWaitAction_3,
    kWaitAction_4,
    kWaitAction_5
};

struct BSTaskManagerTaskCycleComleteEvent;
class IOManager;
class IOManagerThread;
class IOSystemTask;

// A task of the IO manager: an intrusive RB-tree node of the schedule tree (key at 0x08, left at 0x10, right at 0x18,
// root back-pointer at 0x20, tagged parent link at 0x28 where bit 0 is color) and intrusive reference count at 0x30.
class IOTask
{
public:
    virtual ~IOTask();   // slot 0: scalar deleting destructor

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    unsigned __int64 iKey;             // 0x08
    IOTask* pLeft;                     // 0x10
    IOTask* pRight;                    // 0x18
    IOTask** ppRoot;                   // 0x20
    unsigned __int64 uiParentAndBlack; // 0x28
    volatile long iRefCount;           // 0x30
    int eState;                        // 0x34
    const bool bPausable;              // 0x38
};

// The engine's intrusive smart pointer over types providing IncRefCount / DecRefCount.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

typedef CRITICAL_SECTION BSCriticalSection;

// src: PC_PDB_2019 (class IOManager, size 5248)
class IOManager
    : public BSTEventSource<BSTaskManagerWaitAction>
    , public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // 128-byte aligned post-process queue (0x1280 bytes at IOManager+0x100): lockless queue + priority buckets.
    class __declspec(align(128)) ProcessQueue
    {
    public:
        void RemoveAll();   // 0x141ca2820

        IOTask* pRingBuffer[512];                        // 0x0000
        __declspec(align(128)) unsigned int uiStart;     // 0x1000
        __declspec(align(128)) unsigned int uiEnd;       // 0x1080
        __declspec(align(128)) unsigned int uiAlloc;     // 0x1100
        __declspec(align(128)) unsigned int uiCommit;    // 0x1180
        __declspec(align(128)) unsigned __int64 priorityHeads[6]; // 0x1200
        unsigned __int64 freeHead;                       // 0x1230
        void* unk1238;                                   // 0x1238
        NiPointer<IOTask>* pTaskStorage;                 // 0x1240
        int* pNextIndex;                                 // 0x1248
        BSNonReentrantSpinLock queueLock;                // 0x1250
        unsigned int unk1254;                            // 0x1254
        unsigned int unk1258;                            // 0x1258
        unsigned int uiCount;                            // 0x125C
    };

    virtual ~IOManager();   // slot 0
    void CancelTask(IOTask* task, void* arg);   // 0x141ca3420
    void CancelAllTasks();                      // 0x141ca3f10

    ProcessQueue PostProcessQueue;                                  // 0x0100 (256)
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;           // 0x1380 (4992)
    BSCriticalSection SystemTaskProt;                               // 0x1398 (5016)
    IOManagerThread* pThread;                                       // 0x13C0 (5056)
    volatile int* pBucketCounts;                                    // 0x13C8 (5064)
    IOTask* pSchedRoot;                                             // 0x13D0 (5072)
    IOTask* pSchedLowest;                                           // 0x13D8 (5080)
    IOSystemTask* pSystemTasks;                                     // 0x13E0 (5088)
    void* pGetExternalCountCallback;                                // 0x13E8 (5096)
    void* pUpdateQueueCallback;                                     // 0x13F0 (5104)
    void* pUpdateSecondaryQueueCallback;                            // 0x13F8 (5112)
    void* pLoadQueuedPriorityCallback;                              // 0x1400 (5120)
    void* pLoadQueuedPriorityStartedCallback;                       // 0x1408 (5128)
    void* pPauseCallback;                                           // 0x1410 (5136)
    void* pResumeCallback;                                          // 0x1418 (5144)
    unsigned int iIOManagerThreadID;                                // 0x1420 (5152)
    IO_TASK_PRIORITY eLoadingQueuedPriority;                        // 0x1424 (5156)
    const unsigned int uiNumTaskBuckets;                            // 0x1428 (5160)
    volatile unsigned int uiBucketCountTotal;                       // 0x142C (5164)
    volatile unsigned int uiQueuedCount;                            // 0x1430 (5168)
    volatile long Ctrl;                                             // 0x1434 (5172; BSTAtomicValue<unsigned int>)
    bool bTasksPaused;                                              // 0x1438 (5176)
};

// @f4-second-body 0x141ca4f30
// The get-next-task lambda of CancelAllTasks: captures this, locks Ctrl for read, advances to the next scheduled task.
class lambda_15ebfcc2adbc6197d977024eab38e4a6
{
public:
    void operator()(NiPointer<IOTask>& spcurr) const   // 0x141ca4f30
    {
        long value = m_pManager->Ctrl;
        unsigned int spin = 0;
        long actual;
        long expected;
        do
        {
            expected = value & 0x7fffffff;
            actual = _InterlockedCompareExchange(&m_pManager->Ctrl, expected + 1, expected);
            value = actual;
            if (actual != expected)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
        } while (actual != expected);

        IOTask* pLowest = m_pManager->pSchedLowest;
        IOTask* pOld = spcurr;
        if (pOld == pLowest)
        {
            IOTask* nextTask = nullptr;
            IOTask* node = pOld;
            if (node)
            {
                if (node->pRight)
                {
                    nextTask = node->pRight;
                    while (nextTask->pLeft)
                        nextTask = nextTask->pLeft;
                }
                else
                {
                    IOTask* parent = reinterpret_cast<IOTask*>(node->uiParentAndBlack & ~1ull);
                    while (parent && !nextTask)
                    {
                        if (parent->pLeft == node)
                        {
                            nextTask = parent;
                        }
                        else
                        {
                            node = parent;
                            parent = reinterpret_cast<IOTask*>(parent->uiParentAndBlack & ~1ull);
                        }
                    }
                }
            }
            spcurr = nextTask;
        }
        else
        {
            spcurr = pLowest;
        }

        _mm_mfence();
        _InterlockedDecrement(&m_pManager->Ctrl);
    }

    IOManager* m_pManager;   // 0x0
};

// src: PC_PDB_2019 0x141ca3f10
void IOManager::CancelAllTasks()
{
    lambda_15ebfcc2adbc6197d977024eab38e4a6 getNext = { this };
    NiPointer<IOTask> spcurr;
    getNext(spcurr);
    while (spcurr)
    {
        CancelTask(spcurr, nullptr);
        getNext(spcurr);
    }
    PostProcessQueue.RemoveAll();
}
}   // namespace f4m_141ca3f10

// @f4 0x141ca4540
// IOManager::RemoveSystemTask   iomanager.cpp:1761
namespace f4m_141ca4550 {
struct Owner_141ca4550
{
    char unk00[0x1398];          
    CRITICAL_SECTION section;    
    char unk13c0[0x20];          
    void* unk13e0;               
};

struct RefObject_141ca4550
{
    virtual void unk00(int flags) = 0;   
    long refCount;               
    char unk0c[4];               
    uint64_t unk10;              
    uint64_t unk18;              
};

struct SectionGuard_141ca4550
{
    CRITICAL_SECTION* section;   
    SectionGuard_141ca4550(CRITICAL_SECTION* s) : section(s) { EnterCriticalSection(section); }
    ~SectionGuard_141ca4550() { if (section) LeaveCriticalSection(section); }
};

void IOManager_RemoveSystemTask(Owner_141ca4550* self, RefObject_141ca4550* object)
{
    SectionGuard_141ca4550 guard(&self->section);
    self->unk13e0 = 0;
    object->unk18 = 0;
    object->unk10 = 0;
    if (_InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}
}   // namespace f4m_141ca4550

// @f4 0x141ca4a30
// IOManager::OnProcessSystemTasks   iomanager.cpp:1682
namespace f4m_141ca4a40 {
struct ListNode_141ca4a40
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    long refCount;                            
    uint32_t unk0c;                           
    ListNode_141ca4a40* prev;                 
    ListNode_141ca4a40* next;                 
};

struct Owner_141ca4a40
{
    uint8_t unk00[0x1398];                    
    CRITICAL_SECTION criticalSection;         
    uint8_t unk13c0[0x20];                    
    ListNode_141ca4a40* head;                 
};

struct CriticalSectionGuard_141ca4a40
{
    explicit CriticalSectionGuard_141ca4a40(CRITICAL_SECTION* section) : section(section) { EnterCriticalSection(section); }
    ~CriticalSectionGuard_141ca4a40() { if (section) LeaveCriticalSection(section); }
    CRITICAL_SECTION* section;                
};

void IOManager_OnProcessSystemTasks(Owner_141ca4a40* owner)
{
    CriticalSectionGuard_141ca4a40 guard(&owner->criticalSection);

    ListNode_141ca4a40* current = owner->head;
    ListNode_141ca4a40* sentinel = current;

    while (current != 0)
    {
        ListNode_141ca4a40* next = current->next;
        if (current->unk08())
        {
            ListNode_141ca4a40* removed = current;
            if (next == current)
            {
                current = 0;
                owner->head = 0;
            }
            else
            {
                next->prev = current->prev;
                if (current == sentinel)
                    sentinel = next;
                current->prev->next = next;
                current = next;
            }
            removed->next = 0;
            removed->prev = 0;
            if (_InterlockedDecrement(&removed->refCount) == 0)
                removed->unk00(1);
        }
        else
        {
            if (next == sentinel)
            {
                owner->head = sentinel;
                break;
            }
            current = next;
        }
    }
}
}   // namespace f4m_141ca4a40

// @f4 0x141ca7490
// IOManagerThread::ThreadProc   iomanager.cpp:166
namespace f4m_141ca74a0 {
enum BS_TASK_STATE : long { Queued = 1, Running = 3, Canceled = 5 };
enum IO_TASK_PRIORITY : int { IO_PRIORITY_DEFAULT = 0 };
class IOTask {
  public:
    virtual ~IOTask();
    virtual bool GetDescription(char *, unsigned) const;
    virtual bool Process();
    virtual void Reserved3();
    virtual void Cancel(BS_TASK_STATE, void *);
    virtual void PostProcess();
    virtual void Reserved6();
    virtual void Requeue(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

  private:
    friend class IOManagerThread;
    virtual bool TryCompleteTask();

  public:
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    IOTask();
    struct Transition {
        bool operator()(BS_TASK_STATE &state, BS_TASK_STATE from, BS_TASK_STATE next) const {
            return _InterlockedCompareExchange(reinterpret_cast<long *>(&state), next, from) == from;
        }
    };
    bool ChangeState(BS_TASK_STATE from, BS_TASK_STATE next) { return Transition()(eState, from, next); }
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }
};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) {
        if (other.ptr)
            other.ptr->IncRefCount();
        ptr = other.ptr;
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};
class BSTArrayIteratorBase {
  public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T *current;
    explicit BSTArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    BSTArrayIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template <class T> static inline BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? 0 : static_cast<T *>(array.data));
}
template <class T> static inline BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? 0 : static_cast<T *>(array.data) + array.size);
}
typedef NiPointer<IOTask> TaskPtr;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
namespace BSResource {
class IEntryDB;
}
class IOManager;
class IOManagerThread;
struct BSTaskManagerTaskCycleComleteEvent;
// Notify receives the task cycle event source as its first argument.
extern void BSTEventSource_Notify_2(BSTEventSource<BSTaskManagerTaskCycleComleteEvent> *source,
                          const BSTaskManagerTaskCycleComleteEvent &event);
class IOManager {
  public:
    struct DBEntry {
        BSResource::IEntryDB *pDB;
        char resourceState[0x10];
    };
    char managerHeader[0x60];
    BSTEventSource<BSTaskManagerTaskCycleComleteEvent> taskCycleSource;
    char queueAlignment[0x48];
    char PostProcessQueue[0x1280];
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;
    char SystemTaskProt[0x28];
    IOManagerThread *pThread;
    volatile long *pBucketCounts;
    IOTask *pSchedRoot;
    char scheduleState[0x38];
    void (*pPauseCallback)();
    void (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile long uiBucketCountTotal, uiQueuedCount;
    volatile long Ctrl;
    bool bTasksPaused;
    __forceinline void GetFirstGreaterEqual(TaskPtr &out, unsigned __int64 key, unsigned __int64 &result) {
        long prior = Ctrl;
        unsigned retries = 0;
        long expected;
        do {
            expected = prior & 0x7fffffff;
            prior = _InterlockedCompareExchange(&Ctrl, expected + 1, expected);
            if (prior != expected) {
                if (retries < 10000) {
                    ++retries;
                    Sleep(0);
                } else
                    Sleep(1);
            }
        } while (prior != expected);
        IOTask *best = 0;
        unsigned __int64 bestKey = 0x07ffffffffffffffULL;
        for (IOTask *node = pSchedRoot; node && bestKey != key;) {
            if (node->iKey >= key && node->iKey < bestKey) {
                best = node;
                bestKey = node->iKey;
            }
            if (key < node->iKey)
                node = node->pLeft;
            else if (key > node->iKey)
                node = node->pRight;
        }
        if (out.ptr != best) {
            IOTask *old = out.ptr;
            if (best)
                _InterlockedIncrement(&best->iRefCount);
            out.ptr = best;
            if (old)
                old->DecRefCount();
        }
        if (best)
            result = best->iKey;
        _mm_mfence();
        _InterlockedDecrement(&Ctrl);
    }

  private:
    friend class IOManagerThread;
    void OnProcessSystemTasks();
    bool OnProcessResources(unsigned __int64);
    bool UnscheduleTask(IOTask *);
    void FinishTask(IOTask *);
    void CancelTask(IOTask *task) {
        if (UnscheduleTask(task)) {
            unsigned bucket = unsigned(task->iKey >> 56) * 5 + static_cast<unsigned char>(task->iKey >> 48);
            _InterlockedDecrement(&pBucketCounts[bucket]);
            _InterlockedDecrement(&uiBucketCountTotal);
            _InterlockedDecrement(&uiQueuedCount);
        }
    }
};
class BSEventFlag {
  public:
    void *handle;
};
namespace BSSystemFileStreamer {
BSEventFlag *SetThreadEventFlag(BSEventFlag *);
}
extern bool DAT_1461e0943;
namespace BSGraphics {
class Context;
class Renderer {
  public:
    void SetContext(Context *);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
namespace BSSystemFileStreamer {
void WaitInactive(unsigned);
}
namespace BSResource {
class IEntryDB {
  public:
    void FlushPostFlushNotify(unsigned);
};
} // namespace BSResource
struct BSTaskManagerTaskCycleComleteEvent {
    unsigned threadID;
};
class IOManagerThread {
  public:
    virtual unsigned ThreadProc();
    char threadState[0x78];
    unsigned __int64 PauseResumeRequest;
    BSEventFlag TaskEvent;
    bool bExit;
    char taskThreadData[0x2f];
    IOManager *pOwner;
    volatile bool bExited;
    __forceinline unsigned __int64 NextTask(TaskPtr &task, unsigned __int64 lower) {
        for (;;) {
            pOwner->OnProcessSystemTasks();
            unsigned __int64 key = 0x07ffffffffffffffULL;
            pOwner->GetFirstGreaterEqual(task, lower, key);
            if (task.ptr || !pOwner->OnProcessResources(key))
                return key;
        }
    }
};
// src: PC_PDB_2019 0x141ca74a0
unsigned IOManagerThread::ThreadProc() {
    BSSystemFileStreamer::SetThreadEventFlag(&TaskEvent);
    if (DAT_1461e0943)
        BSGraphics_gRenderer.SetContext(0);
    BSTaskManagerTaskCycleComleteEvent tccEvent = {GetCurrentThreadId()};
    const unsigned __int64 maxKey = 0x07ffffffffffffffULL;
    unsigned timeout = ~0u;
    while (!bExit) {
        WaitForSingleObjectEx(TaskEvent.handle, timeout == ~0u ? 2000 : timeout, 0);
        TaskPtr task;
        unsigned __int64 lower = 0;
        timeout = ~0u;
        unsigned __int64 key = NextTask(task, 0);
        unsigned __int64 previous = maxKey;
        while (task.ptr && timeout == ~0u) {
            if (task.ptr->eState == Canceled) {
                pOwner->CancelTask(task.ptr);
            } else {
                unsigned __int64 limit = key;
                bool processResources = true;
                if (static_cast<unsigned char>(key >> 48) == 0) {
                    processResources = (key >> 56) > 0;
                    limit -= static_cast<unsigned __int64>(processResources) << 56;
                }
                if (previous == key)
                    limit |= 0xff000000000000ULL;
                if (!(processResources && pOwner->OnProcessResources(limit))) {
                    if (task.ptr->eState == Canceled) {
                        pOwner->CancelTask(task.ptr);
                    } else {
                        unsigned __int64 pause = PauseResumeRequest;
                        if (task.ptr->bPausable && unsigned(pause) != unsigned(pause >> 32)) {
                            lower = key + 1;
                        } else if (task.ptr->ChangeState(Queued, Running)) {
                            if (task.ptr->TryCompleteTask())
                                pOwner->FinishTask(task.ptr);
                            else {
                                task.ptr->ChangeState(Running, Queued);
                                if (!pOwner->OnProcessResources(maxKey))
                                    timeout = 8;
                                previous = key;
                            }
                        } else if (task.ptr->eState == Canceled) {
                            pOwner->CancelTask(task.ptr);
                        }
                    }
                }
            }
            key = NextTask(task, lower);
        }
        for (IOManager::DBEntry &entry : pOwner->ResourceDBA) {
            BSResource::IEntryDB *db = entry.pDB;
            for (unsigned priority = 0; priority < 8; ++priority)
                db->FlushPostFlushNotify(priority);
        }
        BSTEventSource_Notify_2(&pOwner->taskCycleSource, tccEvent);
    }
    BSSystemFileStreamer::WaitInactive(~0u);
    bExited = true;
    return 0;
}
}   // namespace f4m_141ca74a0

// @f4 0x142af4450
// `dynamic initializer for 'iPostProcessMilliseconds''   iomanager.cpp:723
namespace f4m_142af4460 {
// src: PC_PDB_2019 0x142af4460: iPostProcessMilliseconds. One definition, two functions: its dynamic initializer 0x142af4460 and its atexit
// destructor 0x142bfe3e0.
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
}   // namespace f4m_142af4460

// @f4 0x142af44b0
// `dynamic initializer for 'iPostProcessMillisecondsEditor''   iomanager.cpp:725
namespace f4m_142af44c0 {
// src: PC_PDB_2019 0x142af44c0: iPostProcessMillisecondsEditor. One definition, two functions: its dynamic initializer 0x142af44c0 and its atexit
// destructor 0x142bfe420.
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
}   // namespace f4m_142af44c0

// @f4 0x142af4510
// `dynamic initializer for 'iPostProcessMillisecondsLoadingQueuedPriority''   iomanager.cpp:724
namespace f4m_142af4520 {
// src: PC_PDB_2019 0x142af4520: iPostProcessMillisecondsLoadingQueuedPriority. One definition, two functions: its dynamic initializer 0x142af4520 and its atexit
// destructor 0x142bfe460.
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
}   // namespace f4m_142af4520

// @f4 0x142af4570
// `dynamic initializer for 'iPostProcessTaskWarningMilliseconds''   iomanager.cpp:726
namespace f4m_142af4580 {
// src: PC_PDB_2019 0x142af4580: iPostProcessTaskWarningMilliseconds. One definition, two functions: its dynamic initializer 0x142af4580 and its atexit
// destructor 0x142bfe4a0.
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);
}   // namespace f4m_142af4580

// @f4 0x142bfe3d0
// `dynamic atexit destructor for 'iPostProcessMilliseconds''
namespace f4m_142bfe3e0 {
// src: PC_PDB_2019 0x142af4460: iPostProcessMilliseconds. One definition, two functions: its dynamic initializer 0x142af4460 and its atexit
// destructor 0x142bfe3e0.
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
}   // namespace f4m_142bfe3e0

// @f4 0x142bfe410
// `dynamic atexit destructor for 'iPostProcessMillisecondsEditor''
namespace f4m_142bfe420 {
// src: PC_PDB_2019 0x142af44c0: iPostProcessMillisecondsEditor. One definition, two functions: its dynamic initializer 0x142af44c0 and its atexit
// destructor 0x142bfe420.
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
}   // namespace f4m_142bfe420

// @f4 0x142bfe450
// `dynamic atexit destructor for 'iPostProcessMillisecondsLoadingQueuedPriority''
namespace f4m_142bfe460 {
// src: PC_PDB_2019 0x142af4520: iPostProcessMillisecondsLoadingQueuedPriority. One definition, two functions: its dynamic initializer 0x142af4520 and its atexit
// destructor 0x142bfe460.
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
}   // namespace f4m_142bfe460

// @f4 0x142bfe490
// `dynamic atexit destructor for 'iPostProcessTaskWarningMilliseconds''
namespace f4m_142bfe4a0 {
// src: PC_PDB_2019 0x142af4580: iPostProcessTaskWarningMilliseconds. One definition, two functions: its dynamic initializer 0x142af4580 and its atexit
// destructor 0x142bfe4a0.
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);
}   // namespace f4m_142bfe4a0
