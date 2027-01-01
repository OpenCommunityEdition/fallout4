#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanager.local.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"

extern IOManager *pIOManager;

#ifdef BETAVERSION
SettingT<INISettingCollection> bPerfBudgetManagerEnabled("bPerfBudgetManagerEnabled:General", true);
#endif

BSTaskThread::~BSTaskThread() {}

void BSTaskThread::SignalTask() {
    if (GetCurrentThreadId() != m_ThreadID)
        TaskEvent.Signal();
}

IOManagerThread::~IOManagerThread() {}

unsigned __int64 IOManagerScheduleAccess::QMaxKeyValue() {
    return 0x7FFFFFFFFFFFFFF;
}

unsigned __int64 IOManagerScheduleAccess::QKey(const IOTask *apTask) {
    return apTask->GetKey();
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

unsigned __int64 IOManager::GetMaxKeyValue() const {
    return 0x7FFFFFFFFFFFFFF;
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
