#pragma once
#include <intrin.h>
#include "bscore/bsassert.h"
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

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsmain\\IOManager.h"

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
    static unsigned __int64 SetPauseCount(unsigned __int64 aValue, unsigned int aCount) {
        return (aValue & 0xffffffff00000000ull) | aCount;
    }

    static unsigned __int64 SetResumeCount(unsigned __int64 aValue, unsigned int aCount) {
        return (aValue & 0xffffffffull) | (static_cast<unsigned __int64>(aCount) << 32);
    }

public:
    static void *operator new(unsigned __int64, void *);
    static void *operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void *ptr);
    BSTaskThread();
    virtual ~BSTaskThread();
    virtual unsigned int ThreadProc() = 0;
    void SignalTask();
    bool Pause();
    bool Resume();
    void SetExit() { bExit = true; }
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
    __declspec(align(64)) BSTAtomicValue<unsigned __int64> PauseResumeRequest;
    BSEventFlag TaskEvent;
    bool bExit;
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
    BSTaskManagerTaskCycleComleteEvent() : NotifyThread(GetCurrentThreadId()) {}
    ~BSTaskManagerTaskCycleComleteEvent() {}
    unsigned int QThreadID() const { return NotifyThread; }

private:
    unsigned int NotifyThread;
};

enum IOKeyBits : unsigned __int64 {
    IO_TASK_FILE_INDEX_MASK = 0xff000000000000,
    IO_TASK_FILE_OFFSET_MASK = 0xffffffff0000,
    IO_TASK_PRIORITY_MASK = 0xff00000000000000,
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
        unsigned int GetCount() const { return uiCount; }
        void Push(IOTask *apTask);
        void Pop(NiPointer<IOTask> &aspTask);
        void RemoveAll();
    private:
        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex);
        unsigned int PopIndexQueue(unsigned int auiQueueIndex);
        void ConsumeAdds();
        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;
        BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;
        unsigned int IndexQueueA[7][2];
        void *pMemoryRoot;
        IOTask **TaskA;
        unsigned int *LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
    };
    struct DBEntry {
        DBEntry(const IOManager::DBEntry &aRhs);
        DBEntry(BSResource::IEntryDB *apDB, unsigned int aBatchMax, unsigned int aFileGroup);
        DBEntry();
        ~DBEntry();
    private:
        const IOManager::DBEntry &operator=(const IOManager::DBEntry &);
    public:
        BSResource::IEntryDB *pDB;
        const unsigned int BatchMax;
        const unsigned int FileGroup;
        unsigned int BatchCurr;
        bool bTriggerOnEmpty;
    };
    virtual ~IOManager();
    IOManager();
    void Shutdown();
    bool RemoveTask(IOTask *apTask);
    bool AddTask(IOTask *apTask);
    bool RequeueTask(IOTask *apTask, IO_TASK_PRIORITY aeNewPriority);
    void CancelTask(IOTask *apTask, void *apTaskOwner);
    bool TryCancelTask(IOTask *apTask, void *apTaskOwner);
    void WaitForTask(IOTask *apTask);
    void ForceSignal();
    bool UpdateQueue();
    void AddPostProcessTask(IOTask *apTask);
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
    void LoadAllQueuedPriorities() { LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW); }
    void RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
    void CancelAllTasks();
    void Pause();
    void Resume();

    bool PauseIfNotInIOManagerThread() {
        if (GetCurrentThreadId() != iIOManagerThreadID) {
            Pause();
            return true;
        }
        return false;
    }

    bool IsLoadingQueuedPriority() const { return eLoadingQueuedPriority != IO_TASK_PRIORITY_COUNT; }
    unsigned int GetPostProcessingCount() { return PostProcessQueue.GetCount(); }
    void ForceHighestPriority() { eLoadingQueuedPriority = IO_TASK_PRIORITY_VERY_LOW; }
    void StopForcingHighestPriority();
    unsigned int GetQueuedCount() const { return uiQueuedCount; }
    bool GetPaused() const { return bTasksPaused; }
    unsigned int GetThreadID() const { return iIOManagerThreadID; }
    unsigned int GetBucketCount(unsigned int aiBucket) const { return pBucketCounts[aiBucket]; }
    unsigned int GetCumulativeBucketCount(unsigned int aiBucket) const;
    void SetGetExternalCountCallback(unsigned int (*apCallback)()) { pGetExternalCountCallback = apCallback; }
    void SetUpdateQueueCallback(void (*apCallback)()) { pUpdateQueueCallback = apCallback; }
    void SetUpdateSecondaryQueueCallback(bool (*apCallback)()) { pUpdateSecondaryQueueCallback = apCallback; }
    void SetLoadQueuedPriorityCallback(void (*apCallback)(float)) { pLoadQueuedPriorityCallback = apCallback; }
    void SetLoadQueuedPriorityStartedCallback(void (*apCallback)()) { pLoadQueuedPriorityStartedCallback = apCallback; }
    void SetPauseCallback(void (*apCallback)()) { pPauseCallback = apCallback; }
    void SetResumeCallback(void (*apCallback)()) { pResumeCallback = apCallback; }
    unsigned int GetExternalCount() const { return pGetExternalCountCallback ? pGetExternalCountCallback() : 0; }
    IO_TASK_PRIORITY GetLoadingQueuedPriority() const { return eLoadingQueuedPriority; }
    void SetLoadingQueuedPriority(IO_TASK_PRIORITY aePriority) { eLoadingQueuedPriority = aePriority; }
    void RegisterResourceDB(BSResource::IEntryDB *apDB, unsigned int aBatchMax, unsigned int aFileGroup);
    void UnregisterAllResourceDB();
    void Notify(const BSTaskManagerTaskCycleComleteEvent &aeAction);
    void Notify(BSTaskManagerWaitAction aeAction);
    unsigned __int64 GetMaxKeyValue() const;
    unsigned __int64 GetBestTask(NiPointer<IOTask> &arspTask, unsigned __int64 aMinKey);
    void GetFirstGreaterEqual(NiPointer<IOTask> &arspTask, unsigned __int64 aiKey);
    static unsigned int GetBucketForKey(unsigned __int64 aiKey);
    static void OnRequestQueuedCB();
    void InstallSystemTask(IOSystemTask *apTask);
    void RemoveSystemTask(IOSystemTask *apTask);
    void SetThreadAffinityEnabled(bool aEnabled);
    void OnTaskLoopExit();
private:
    bool OnProcessResources(unsigned __int64 aiKey);
    bool ScheduleTask(IOTask *apTask);
    bool UnscheduleTask(IOTask *apTask);
    bool RunTask(IOTask *apTask);
    void FinishTask(IOTask *apTask);
    void OnProcessSystemTasks();
    IOManager::ProcessQueue PostProcessQueue;
    BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator> ResourceDBA;
    BSCriticalSection SystemTaskProt;
    IOManagerThread *pThread;
    volatile int *pBucketCounts;
    IOTask *pSchedRoot;
    IOTask *pSchedLowest;
    IOSystemTask *pSystemTasks;
    unsigned int (*pGetExternalCountCallback)();
    void (*pUpdateQueueCallback)();
    bool (*pUpdateSecondaryQueueCallback)();
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)();
    void (*pPauseCallback)();
    void (*pResumeCallback)();
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
};

extern IOManager *pIOManager;

class IOManagerAutoPause {
    IOManagerAutoPause(const IOManagerAutoPause &);
public:
    IOManagerAutoPause();
    ~IOManagerAutoPause();
private:
    const IOManagerAutoPause &operator=(const IOManagerAutoPause &);
    bool bPaused;
};

class IOTask {
    friend class IOManager;
    friend struct IOManagerScheduleAccess;

public:
    virtual ~IOTask();
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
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

    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<volatile long *>(&iRefCount));
        BSASSERT(480, iRefCount >= 0, "iRefCount >= 0");
        BSASSERT(481, iRefCount < MAX_REF_COUNT, "iRefCount < MAX_REF_COUNT");
    }

    void DecRefCount() {
        int ires1 = _InterlockedDecrement(reinterpret_cast<volatile long *>(&iRefCount));
        BSASSERT(490, ires1 >= 0, "ires1 >= 0");
        BSASSERT(491, ires1 < MAX_REF_COUNT, "ires1 < MAX_REF_COUNT");
        if (ires1 == 0) {
            BSASSERT(494, iRefCount == 0, "iRefCount == 0");
            delete this;
        }
    }

    unsigned int GetRefCount() const { return iRefCount; }
    static unsigned int GetTotalIOTaskCount() { return iTotalIOTaskCount; }
    unsigned char GetPriority() const { return GetPriorityFromKey(iKey); }
    void SetPriority(unsigned char acPriority) {
        iKey = (iKey & 0x00ffffffffffffffull) + (static_cast<unsigned __int64>(acPriority) << 56);
    }
    IO_TASK_PRIORITY GetIOTaskPriority() const { return static_cast<IO_TASK_PRIORITY>(GetPriority()); }
    void SetIOTaskPriority(IO_TASK_PRIORITY aePriority) { SetPriority(static_cast<unsigned char>(aePriority)); }

    void SetKey(IO_FILE_INDEX acFileIndex, unsigned int aiOffset, unsigned char acPriority, unsigned short asCounter) {
        iKey = __ll_lshift(acPriority, IO_TASK_FILE_PRIORITY_SHIFT) +
               (static_cast<unsigned __int64>(acFileIndex) << IO_TASK_FILE_INDEX_SHIFT) +
               __ll_lshift(aiOffset, IO_TASK_FILE_OFFSET_SHIFT) + asCounter;
    }

    void IncrementCounter() { iKey = (iKey & ~IO_TASK_COUNTER_MASK) + GetNextCounter(); }
    unsigned short GetNextCounter() {
        return static_cast<unsigned short>(_InterlockedIncrement(reinterpret_cast<volatile long *>(&iStaticCounter)));
    }
    unsigned int GetNextOffset() { return _InterlockedIncrement(reinterpret_cast<volatile long *>(&iStaticOffset)); }
    void AddToPostProcessQueue() { pIOManager->AddPostProcessTask(this); }
    static unsigned char GetFileIndexFromKey(unsigned __int64 aiKey) { return aiKey >> IO_TASK_FILE_INDEX_SHIFT; }
    static unsigned int GetOffsetFromKey(unsigned __int64 aiKey) { return aiKey >> IO_TASK_FILE_OFFSET_SHIFT; }
    static unsigned char GetPriorityFromKey(unsigned __int64 aiKey) { return aiKey >> IO_TASK_FILE_PRIORITY_SHIFT; }
    bool QPausable() const { return bPausable; }
private:
    IOTask &operator=(const IOTask &);
    static const int MAX_REF_COUNT = 100000;
    static volatile int iTotalIOTaskCount;
protected:
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;
    unsigned __int64 iKey;
    IOTask *pLeft;
    IOTask *pRight;
    IOTask **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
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
    IOSystemTask &operator=(const IOSystemTask &);
    IOSystemTask *pLeft;
    IOSystemTask *pRight;
};
