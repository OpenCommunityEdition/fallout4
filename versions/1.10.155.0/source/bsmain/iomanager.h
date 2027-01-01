#pragma once
#include <intrin.h>
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bstlocklessqueue.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"

class BSTArrayHeapAllocator;
class IOManagerAutoPause;
class IOManagerThread;
class IOSystemTask;
class IOTask;
struct BSTaskManagerTaskCycleComleteEvent;
template <class T> class NiPointer;
namespace BSResource { class IEntryDB; }

class BSTaskThread : public BSThread {
protected:
    static unsigned int ToPausedCount(unsigned __int64 aValue) { return aValue; }
    static unsigned int ToResumeCount(unsigned __int64 aValue) { return aValue >> 32; }
    static unsigned __int64 SetPauseCount(unsigned __int64 aValue, unsigned int aCount);
    static unsigned __int64 SetResumeCount(unsigned __int64 aValue, unsigned int aCount);
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    BSTaskThread();
    virtual ~BSTaskThread();
    virtual unsigned int ThreadProc() = 0;
    void SignalTask();
    bool Pause();
    bool Resume();
    void SetExit();
    static void SetPauseSleepEnabled(bool abEnable) { sDoPauseSleep = abEnable; }
    static void SetPauseSleepValue(int aiValue) { sPauseSleepValue = aiValue; }
    static void SetUpdateSleepEnabled(bool abEnable) { sDoUpdateSleep = abEnable; }
    static void SetUpdateSleepValue(int aiValue) { sUpdateSleepValue = aiValue; }
    static void DoPauseSleep();
    static void DoUpdateSleep();
protected:
    void WaitTask(unsigned int aTimeoutMS);
    static const unsigned __int64 ResumeIncrC;
    static const unsigned __int64 ResumeMaskC;
    static const unsigned __int64 PauseMaskC;
    static bool sDoPauseSleep;
    static int sPauseSleepValue;
    static bool sDoUpdateSleep;
    static int sUpdateSleepValue;
    BSTAtomicValue<unsigned __int64> PauseResumeRequest;  // 0x80
    BSEventFlag TaskEvent;  // 0x88
    bool bExit;  // 0x90
};

enum BS_TASK_STATE {
    BS_TASK_STATE_PENDING,
    BS_TASK_STATE_QUEUED,
    BS_TASK_STATE_MOVING,
    BS_TASK_STATE_RUNNING,
    BS_TASK_STATE_FINISHED,
    BS_TASK_STATE_COMPLETED,
    BS_TASK_STATE_CANCELED,
    BS_TASK_STATE_POST_PROCESSING,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff,
};

enum IO_MANAGER_DEVICES {
    IO_MANAGER_DEVICE_HDD,
    IO_MANAGER_DEVICE_COUNT,
};

enum BSTaskManagerWaitAction {
    BSTM_WA_CANCEL_TASK,
    BSTM_WA_WAIT_TASK,
    BSTM_WA_PAUSE_MANAGER,
    BSTM_WA_RESUME_MANAGER,
};

struct BSTaskManagerTaskCycleComleteEvent {
    BSTaskManagerTaskCycleComleteEvent(const BSTaskManagerTaskCycleComleteEvent &);
    BSTaskManagerTaskCycleComleteEvent();
    ~BSTaskManagerTaskCycleComleteEvent();
    const BSTaskManagerTaskCycleComleteEvent & operator=(const BSTaskManagerTaskCycleComleteEvent &);
    unsigned int QThreadID() const;
private:
    unsigned int NotifyThread;  // 0x0
};

enum IOKeyBits : unsigned __int64 {
    IO_TASK_FILE_INDEX_MASK = 0xff000000000000,
    IO_TASK_FILE_OFFSET_MASK = 0xffffffff0000,
    IO_TASK_PRIORITY_MASK = -72057594037927936,
    IO_TASK_COUNTER_MASK = 0xffff,
    IO_TASK_FILE_INDEX_SHIFT = 48,
    IO_TASK_FILE_OFFSET_SHIFT = 16,
    IO_TASK_FILE_PRIORITY_SHIFT = 56,
};

class IOManager : public BSTEventSource<BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent> {
public:
    class ProcessQueue {
    public:
        typedef BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueueType;
        ProcessQueue();
        ~ProcessQueue();
        unsigned int GetCount() const;
        void Push(IOTask * apTask);
        void Pop(NiPointer<IOTask> & aspTask);
        void RemoveAll();
    private:
        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex);
        unsigned int PopIndexQueue(unsigned int auiQueueIndex);
        void ConsumeAdds();
        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;
        BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;  // 0x0
        unsigned int IndexQueueA[7][2];  // 0x1200
        void * pMemoryRoot;  // 0x1238
        IOTask ** TaskA;  // 0x1240
        unsigned int * LinkA;  // 0x1248
        BSNonReentrantSpinLock Lock;  // 0x1250
        unsigned int uiTableSize;  // 0x1254
        unsigned int uiTableAlloc;  // 0x1258
        volatile unsigned int uiCount;  // 0x125c
    };
    struct DBEntry {
        DBEntry(const IOManager::DBEntry & aRhs);
        DBEntry(BSResource::IEntryDB * apDB, unsigned int aBatchMax, unsigned int aFileGroup);
        DBEntry();
        ~DBEntry();
    private:
        const IOManager::DBEntry & operator=(const IOManager::DBEntry &);
    public:
        BSResource::IEntryDB * pDB;  // 0x0
        const unsigned int BatchMax;  // 0x8
        const unsigned int FileGroup;  // 0xc
        unsigned int BatchCurr;  // 0x10
        bool bTriggerOnEmpty;  // 0x14
    };
    virtual ~IOManager();
    IOManager();
    void Shutdown();
    bool RemoveTask(IOTask * apTask);
    bool AddTask(IOTask * apTask);
    bool RequeueTask(IOTask * apTask, IO_TASK_PRIORITY aeNewPriority);
    void CancelTask(IOTask * apTask, void * apTaskOwner);
    bool TryCancelTask(IOTask * apTask, void * apTaskOwner);
    void WaitForTask(IOTask * apTask);
    void ForceSignal();
    bool UpdateQueue();
    void AddPostProcessTask(IOTask * apTask);
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
    void LoadAllQueuedPriorities() { LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW); }
    void RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
    void CancelAllTasks();
    void Pause();
    void Resume();
    bool PauseIfNotInIOManagerThread();
    bool IsLoadingQueuedPriority() const { return eLoadingQueuedPriority != IO_TASK_PRIORITY_COUNT; }
    unsigned int GetPostProcessingCount();
    void ForceHighestPriority() { eLoadingQueuedPriority = IO_TASK_PRIORITY_VERY_LOW; }
    void StopForcingHighestPriority();
    unsigned int GetQueuedCount() const { return uiQueuedCount; }
    bool GetPaused() const { return bTasksPaused; }
    unsigned int GetThreadID() const;
    unsigned int GetBucketCount(unsigned int aiBucket) const;
    unsigned int GetCumulativeBucketCount(unsigned int aiBucket) const;
    void SetGetExternalCountCallback(unsigned int (*apCallback)()) { pGetExternalCountCallback = apCallback; }
    void SetUpdateQueueCallback(void (*apCallback)()) { pUpdateQueueCallback = apCallback; }
    void SetUpdateSecondaryQueueCallback(bool (*apCallback)()) { pUpdateSecondaryQueueCallback = apCallback; }
    void SetLoadQueuedPriorityCallback(void (*apCallback)(float)) { pLoadQueuedPriorityCallback = apCallback; }
    void SetLoadQueuedPriorityStartedCallback(void (*apCallback)()) { pLoadQueuedPriorityStartedCallback = apCallback; }
    void SetPauseCallback(void (*apCallback)()) { pPauseCallback = apCallback; }
    void SetResumeCallback(void (*apCallback)()) { pResumeCallback = apCallback; }
    unsigned int GetExternalCount() const;
    IO_TASK_PRIORITY GetLoadingQueuedPriority() const;
    void SetLoadingQueuedPriority(IO_TASK_PRIORITY);
    void RegisterResourceDB(BSResource::IEntryDB * apDB, unsigned int aBatchMax, unsigned int aFileGroup);
    void UnregisterAllResourceDB();
    void Notify(const BSTaskManagerTaskCycleComleteEvent & aeAction);
    void Notify(BSTaskManagerWaitAction aeAction);
    unsigned __int64 GetMaxKeyValue() const;
    unsigned __int64 GetBestTask(NiPointer<IOTask> & arspTask, unsigned __int64 aMinKey);
    void GetFirstGreaterEqual(NiPointer<IOTask> & arspTask, unsigned __int64 aiKey);
    static unsigned int GetBucketForKey(unsigned __int64 aiKey);
    static void OnRequestQueuedCB();
    void InstallSystemTask(IOSystemTask * apTask);
    void RemoveSystemTask(IOSystemTask * apTask);
    void SetThreadAffinityEnabled(bool aEnabled);
    void OnTaskLoopExit();
private:
    bool OnProcessResources(unsigned __int64 aiKey);
    bool ScheduleTask(IOTask * apTask);
    bool UnscheduleTask(IOTask * apTask);
    bool RunTask(IOTask * apTask);
    void FinishTask(IOTask * apTask);
    void OnProcessSystemTasks();
    IOManager::ProcessQueue PostProcessQueue;  // 0x100
    BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator> ResourceDBA;  // 0x1380
    BSCriticalSection SystemTaskProt;  // 0x1398
    IOManagerThread * pThread;  // 0x13c0
    volatile int * pBucketCounts;  // 0x13c8
    IOTask * pSchedRoot;  // 0x13d0
    IOTask * pSchedLowest;  // 0x13d8
    IOSystemTask * pSystemTasks;  // 0x13e0
    unsigned int (*pGetExternalCountCallback)();  // 0x13e8
    void (*pUpdateQueueCallback)();  // 0x13f0
    bool (*pUpdateSecondaryQueueCallback)();  // 0x13f8
    void (*pLoadQueuedPriorityCallback)(float);  // 0x1400
    void (*pLoadQueuedPriorityStartedCallback)();  // 0x1408
    void (*pPauseCallback)();  // 0x1410
    void (*pResumeCallback)();  // 0x1418
    unsigned int iIOManagerThreadID;  // 0x1420
    IO_TASK_PRIORITY eLoadingQueuedPriority;  // 0x1424
    const unsigned int uiNumTaskBuckets;  // 0x1428
    volatile unsigned int uiBucketCountTotal;  // 0x142c
    volatile unsigned int uiQueuedCount;  // 0x1430
    BSTAtomicValue<unsigned int> Ctrl;  // 0x1434
    bool bTasksPaused;  // 0x1438
};

class IOManagerAutoPause {
    IOManagerAutoPause(const IOManagerAutoPause &);
public:
    IOManagerAutoPause();
    ~IOManagerAutoPause();
private:
    const IOManagerAutoPause & operator=(const IOManagerAutoPause &);
    bool bPaused;  // 0x0
};

class IOTask {
public:
    virtual ~IOTask();
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void *);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
private:
    virtual bool TryCompleteTask();
    IOTask(const IOTask &);
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    unsigned __int64 GetKey() const { return iKey; }
    bool GetTaskPending() const { return eState == BS_TASK_STATE_PENDING; }
    bool GetTaskFinished() const { return eState >= BS_TASK_STATE_FINISHED; }
    bool GetTaskCompleted() const { return eState == BS_TASK_STATE_COMPLETED; }
    bool GetTaskCanceled() const { return eState == BS_TASK_STATE_CANCELED; }
    void SetTaskFinished() { eState = BS_TASK_STATE_COMPLETED; }
    void SetTaskCanceled() { eState = BS_TASK_STATE_CANCELED; }
    BS_TASK_STATE GetState() const { return eState; }
    bool SwitchState(BS_TASK_STATE aCurrentState, BS_TASK_STATE aNewState) {
        return _InterlockedCompareExchange(reinterpret_cast<volatile long *>(&eState), aNewState, aCurrentState) == aCurrentState;
    }
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<volatile long *>(&iRefCount)); }
    void DecRefCount() {
        if (_InterlockedDecrement(reinterpret_cast<volatile long *>(&iRefCount)) == 0)
            delete this;
    }
    unsigned int GetRefCount() const { return iRefCount; }
    static unsigned int GetTotalIOTaskCount();
    unsigned char GetPriority() const { return GetPriorityFromKey(iKey); }
    void SetPriority(unsigned char acPriority) {
        iKey = (iKey & 0x00ffffffffffffffull) + (static_cast<unsigned __int64>(acPriority) << 56);
    }
    IO_TASK_PRIORITY GetIOTaskPriority() const { return static_cast<IO_TASK_PRIORITY>(GetPriority()); }
    void SetIOTaskPriority(IO_TASK_PRIORITY aePriority) { SetPriority(static_cast<unsigned char>(aePriority)); }
    void SetKey(IO_FILE_INDEX acFileIndex, unsigned int aiOffset, unsigned char acPriority, unsigned short asCounter) {
        iKey = (static_cast<unsigned __int64>(acPriority) << 56) + (static_cast<unsigned __int64>(acFileIndex) << 48) +
               (static_cast<unsigned __int64>(aiOffset) << 16) + asCounter;
    }
    void IncrementCounter() { iKey = (iKey & ~0xffffull) + GetNextCounter(); }
    unsigned short GetNextCounter() {
        return static_cast<unsigned short>(_InterlockedIncrement(reinterpret_cast<volatile long *>(&iStaticCounter)));
    }
    unsigned int GetNextOffset() { return _InterlockedIncrement(reinterpret_cast<volatile long *>(&iStaticOffset)); }
    void AddToPostProcessQueue();
    static unsigned char GetFileIndexFromKey(unsigned __int64 aiKey) { return aiKey >> 48; }
    static unsigned int GetOffsetFromKey(unsigned __int64);
    static unsigned char GetPriorityFromKey(unsigned __int64 aiKey) { return aiKey >> 56; }
    bool QPausable() const { return bPausable; }
private:
    IOTask & operator=(const IOTask &);
    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
protected:
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;
    unsigned __int64 iKey;  // 0x8
    IOTask * pLeft;  // 0x10
    IOTask * pRight;  // 0x18
    IOTask ** ppRoot;  // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    volatile int iRefCount;  // 0x30
    BS_TASK_STATE eState;  // 0x34
    const bool bPausable;  // 0x38
};

class IOSystemTask : public BSIntrusiveRefCounted {
public:
    virtual ~IOSystemTask();
    virtual bool Run() = 0;
private:
    IOSystemTask(const IOSystemTask &);
public:
    IOSystemTask();
private:
    IOSystemTask & operator=(const IOSystemTask &);
    IOSystemTask * pLeft;  // 0x10
    IOSystemTask * pRight;  // 0x18
};
