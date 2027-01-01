#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bseventflags.h"
#include "bscore/bssafesleep.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanager.local.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern IOManager *pIOManager;
const unsigned int CTRL_WRITER = 0x80000000;
const unsigned int ENTRY_PRIORITY_COUNT = 8;
const unsigned int BUCKETS_PER_PRIORITY = 5;
#undef BS_FILE
#define BS_FILE "IOManager.cpp"

#ifdef BETAVERSION
SettingT<INISettingCollection> bPerfBudgetManagerEnabled("bPerfBudgetManagerEnabled:General", true);
#endif

BSTaskThread::BSTaskThread() : PauseResumeRequest(0), TaskEvent(0, 0, 0), bExit(false) {
}

BSTaskThread::~BSTaskThread() {}

void BSTaskThread::SignalTask() {
    if (GetCurrentThreadId() != m_ThreadID)
        TaskEvent.Signal();
}

void BSTaskThread::WaitTask(unsigned int aTimeoutMS) {
    TaskEvent.Wait(aTimeoutMS, false);
}

IOManagerThread::~IOManagerThread() {}

void IOManagerThread::WaitExit() {
    unsigned int attempts = 0;
    while (!bExited) {
        if (attempts < 10000) {
            ++attempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}

bool IOManagerScheduleAccess::IsBlack(const IOTask *apTask) { return (apTask->uiParentAndBlack & uiBlackBitMaskC) != 0; }

bool IOManagerScheduleAccess::IsRed(const IOTask *apTask) { return (~apTask->uiParentAndBlack & uiBlackBitMaskC) != 0; }

void IOManagerScheduleAccess::SetBlack(IOTask *apTask, bool abBlack) {
    apTask->uiParentAndBlack = abBlack ? (apTask->uiParentAndBlack | uiBlackBitMaskC) : (apTask->uiParentAndBlack & ~uiBlackBitMaskC);
}

void IOManagerScheduleAccess::SetRed(IOTask *apTask, bool abRed) {
    apTask->uiParentAndBlack = abRed ? (apTask->uiParentAndBlack & ~uiBlackBitMaskC) : (apTask->uiParentAndBlack | uiBlackBitMaskC);
}

IOTask *IOManagerScheduleAccess::QParent(const IOTask *apTask) { return reinterpret_cast<IOTask *>(apTask->uiParentAndBlack & ~uiBlackBitMaskC); }

void IOManagerScheduleAccess::SetParent(IOTask *apTask, IOTask *apParent) {
    apTask->uiParentAndBlack &= uiBlackBitMaskC;
    apTask->uiParentAndBlack |= reinterpret_cast<unsigned __int64>(apParent);
}

IOTask *IOManagerScheduleAccess::QLeftChild(const IOTask *apTask) { return apTask->pLeft; }

IOTask *IOManagerScheduleAccess::QRightChild(const IOTask *apTask) { return apTask->pRight; }

void IOManagerScheduleAccess::SetLeftChild(IOTask *apTask, IOTask *apChild) { apTask->pLeft = apChild; }

void IOManagerScheduleAccess::SetRightChild(IOTask *apTask, IOTask *apChild) { apTask->pRight = apChild; }

IOTask **IOManagerScheduleAccess::QRootPtr(const IOTask *apTask) { return apTask->ppRoot; }

void IOManagerScheduleAccess::SetRootPtr(IOTask *apTask, IOTask **appRoot) { apTask->ppRoot = appRoot; }

unsigned __int64 IOManagerScheduleAccess::QMaxKeyValue() {
    return 0x7FFFFFFFFFFFFFF;
}

unsigned __int64 IOManagerScheduleAccess::QKey(const IOTask *apTask) {
    return apTask->GetKey();
}

IOTask::~IOTask() {
    BSAtomicDecrement(iTotalIOTaskCount);
}

void IOTask::Run() {}

bool IOTask::TryCompleteTask() {
    Run();
    return true;
}

bool IOTask::Process() {
    return false;
}

void IOTask::PostProcess() {}

void IOTask::Requeue(IO_TASK_PRIORITY aeNewPriority) {
    pIOManager->RequeueTask(this, aeNewPriority);
}

void IOTask::Cancel(BS_TASK_STATE aeBS_TASK_STATE, void *apBuffer) {}

unsigned int IOManager::GetBucketForKey(unsigned __int64 aiKey) { return IOTask::GetPriorityFromKey(aiKey) * BUCKETS_PER_PRIORITY + IOTask::GetFileIndexFromKey(aiKey); }

bool IOTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSstrncpy(apDescription, "Unnamed", aiSize);
    return false;
}

IOManager::ProcessQueue::ProcessQueue() : pMemoryRoot(0), TaskA(0), LinkA(0), uiTableSize(0), uiTableAlloc(0), uiCount(0) {
    for (unsigned int i = 0; i < 7; ++i) {
        IndexQueueA[i][0] = 0xFFFFFFFF;
        IndexQueueA[i][1] = 0xFFFFFFFF;
    }
}

IOManager::ProcessQueue::~ProcessQueue() {
    RemoveAll();
    void *pData = pMemoryRoot;
    if (pData)
        ourFree(pData);
}

void IOManager::ProcessQueue::PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex) {
    if (IndexQueueA[auiQueueIndex][1] == 0xFFFFFFFF)
        IndexQueueA[auiQueueIndex][0] = auiIndex;
    else
        LinkA[IndexQueueA[auiQueueIndex][1]] = auiIndex;
    IndexQueueA[auiQueueIndex][1] = auiIndex;
    LinkA[auiIndex] = 0xFFFFFFFF;
}

unsigned int IOManager::ProcessQueue::PopIndexQueue(unsigned int auiQueueIndex) {
    unsigned int uiValue = IndexQueueA[auiQueueIndex][0];
    if (uiValue != 0xFFFFFFFF) {
        unsigned int uiValue2 = LinkA[uiValue];
        if (uiValue2 == 0xFFFFFFFF)
            IndexQueueA[auiQueueIndex][1] = uiValue2;
        IndexQueueA[auiQueueIndex][0] = uiValue2;
    }
    return uiValue;
}

SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);

SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad",
    20);

SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);

namespace {

SettingT<INISettingCollection> fBSTaskTime("fBSTaskTime:General", 2.0f);

}  // namespace

bool IOManager::RemoveTask(IOTask *apTask) {
    const bool bresult = UnscheduleTask(apTask);
    if (bresult) {
        const unsigned int ibucket = GetBucketForKey(apTask->GetKey());
        BSASSERT(983, ibucket < uiNumTaskBuckets, "ibucket < uiNumTaskBuckets");
        BSAtomicDecrement(pBucketCounts[ibucket]);
        BSAtomicDecrement(uiBucketCountTotal);
        BSAtomicDecrement(uiQueuedCount);
    }
    return bresult;
}

bool IOManager::RequeueTask(IOTask *apTask, IO_TASK_PRIORITY aeNewPriority) {
    BS_TASK_STATE estate = apTask->GetState();
    bool bResult = false;
    if (apTask->GetTaskPending()) {
        apTask->SetIOTaskPriority(aeNewPriority);
        bResult = true;
    } else {
        bool bOtherResult = estate <= BS_TASK_STATE_QUEUED && apTask->SwitchState(estate, BS_TASK_STATE_MOVING);
        if (bOtherResult) {
            RemoveTask(apTask);
            apTask->SetIOTaskPriority(aeNewPriority);
            if (apTask->SwitchState(BS_TASK_STATE_MOVING, BS_TASK_STATE_PENDING))
                AddTask(apTask);
            bResult = true;
        }
    }
    return bResult;
}

bool IOManager::RunTask(IOTask *apTask) { return apTask->TryCompleteTask(); }

void IOManager::FinishTask(IOTask *apTask) {
    switch (apTask->eState) {
    case BS_TASK_STATE_RUNNING:
    case BS_TASK_STATE_FINISHED:
        break;
    default:
        BSASSERT(1038, false, "Invalid task state");
        break;
    }
    apTask->eState = BS_TASK_STATE_FINISHED;
    apTask->Finish();
    apTask->eState = BS_TASK_STATE_COMPLETED;
    const bool bresult = RemoveTask(apTask);
    BSASSERT(1045, bresult, "Failed removing finished task.");
}

void IOManager::WaitForTask(IOTask *apTask) {
    unsigned int uiSpins = 0;
    while (apTask->GetState() == BS_TASK_STATE_RUNNING || apTask->GetState() == BS_TASK_STATE_FINISHED) {
        BSTaskManagerWaitAction eAction = BSTM_WA_WAIT_TASK;
        Notify(eAction);
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}

void IOManager::GetFirstGreaterEqual(NiPointer<IOTask> &arspTask, unsigned __int64 aiKey) {
    // The upper bit of Ctrl is set while the tree changes; the others count the readers.
    BSSafeSleep sleeper;
    unsigned int uiwitness = Ctrl.Get();
    bool bfound = false;
    while (!bfound) {
        const unsigned int uioldctrl = uiwitness & ~CTRL_WRITER;
        uiwitness = Ctrl.CAS(uioldctrl, uioldctrl + 1);
        if (uiwitness == uioldctrl) {
            arspTask = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Search(pSchedRoot, aiKey);
            _mm_mfence();
            Ctrl.Decrement();
            bfound = true;
        } else {
            sleeper.Sleep();
        }
    }
}

unsigned int IOManager::GetCumulativeBucketCount(unsigned int aiBucket) const {
    unsigned int iresult = 0;
    for (unsigned int i = 0; i <= aiBucket; ++i)
        iresult += pBucketCounts[i];
    return iresult;
}

void IOManager::Pause() {
    BSTaskManagerWaitAction local = BSTM_WA_PAUSE_MANAGER;
    Notify(local);
    BSTaskThread::SetPauseSleepEnabled(false);
    if (!pThread->Pause()) {
        void (*fn)() = pPauseCallback;
        if (fn)
            fn();
        bTasksPaused = true;
    }
}

void IOManager::Resume() {
    if (pThread->Resume()) {
        if (pResumeCallback)
            pResumeCallback();
        bTasksPaused = false;
    }
    BSTaskManagerWaitAction eTaskManagerWaitAction = BSTM_WA_RESUME_MANAGER;
    BSTEventSource<BSTaskManagerWaitAction>::Notify(eTaskManagerWaitAction);
}

void IOManager::RegisterResourceDB(BSResource::IEntryDB *apDB, unsigned int aBatchMax, unsigned int aFileGroup) {
    ResourceDBA.Add(apDB, aBatchMax, aFileGroup);
}

void IOManager::UnregisterAllResourceDB() {
    ResourceDBA.Clear();
}

unsigned __int64 IOManager::GetMaxKeyValue() const {
    return 0x7FFFFFFFFFFFFFF;
}

void IOManager::OnTaskLoopExit() {
    for (DBEntry curr : ResourceDBA) {
        for (unsigned int prio = 0; prio < ENTRY_PRIORITY_COUNT; ++prio)
            curr.pDB->FlushPostFlushNotify(prio);
    }
}

void IOManager::Notify(BSTaskManagerWaitAction aeAction) {
    BSTEventSource<BSTaskManagerWaitAction>::Notify(aeAction);
}

void IOManager::Notify(const BSTaskManagerTaskCycleComleteEvent &aeAction) {
    BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::Notify(aeAction);
}

IOSystemTask::IOSystemTask() : pLeft(0), pRight(0) {}

IOSystemTask::~IOSystemTask() {}

void IOManager::SetThreadAffinityEnabled(bool aEnabled) {}

IOManager::DBEntry::DBEntry() : pDB(0), BatchMax(0x7FFFFFFF), FileGroup(5), BatchCurr(0x7FFFFFFF), bTriggerOnEmpty(false) {}

IOManager::DBEntry::DBEntry(BSResource::IEntryDB *apDB, unsigned int aBatchMax, unsigned int aFileGroup) : pDB(apDB), BatchMax(aBatchMax),
                            FileGroup(aFileGroup), BatchCurr(aBatchMax), bTriggerOnEmpty(false) {}

IOManager::DBEntry::DBEntry(const IOManager::DBEntry &aRhs) : pDB(aRhs.pDB), BatchMax(aRhs.BatchMax), FileGroup(aRhs.FileGroup),
                            BatchCurr(aRhs.BatchMax), bTriggerOnEmpty(false) {}

IOManager::DBEntry::~DBEntry() {}
