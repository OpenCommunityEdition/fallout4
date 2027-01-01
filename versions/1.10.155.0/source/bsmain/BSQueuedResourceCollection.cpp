#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"

extern IOManager *pIOManager;

BSQueuedResourceCollectionBase::BSQueuedResourceCollectionBase() : QueuedFile(IO_TASK_PRIORITY_VERY_LOW, 0, true), uiBusyCount(0),
                                                               ePreviousPriority(IO_TASK_PRIORITY_VERY_LOW), bWarnOnError(true) {}

BSQueuedResourceCollectionBase::BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abPausable) :
                                                               QueuedFile(aePriority, apParent, abPausable), uiBusyCount(0),
                                                               ePreviousPriority(IO_TASK_PRIORITY_VERY_LOW), bWarnOnError(true) {
    BeginQueuing();
}

bool BSQueuedResourceCollectionBase::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSstrncpy(apDescription, "Queued resource collection", aiSize);
    return false;
}

void BSQueuedResourceCollectionBase::Cancel(BS_TASK_STATE aePreviousState, void *apTaskOwner) {
    if (TryAbort()) {
        QueuedFile::Cancel(aePreviousState, apTaskOwner);
        DoClearHandles();
        DoOnCanceled();
        Aborted();
    }
}

void BSQueuedResourceCollectionBase::Requeue(IO_TASK_PRIORITY aeNewPriority) {
    QueuedFile::Requeue(aeNewPriority);
}

bool BSQueuedResourceCollectionBase::RunRequeueOrForce() {
    unsigned char ucPriority = GetPriority();
    if (ucPriority < ePreviousPriority) {
        unsigned int uiDoOnRequeue = DoOnRequeue(ePreviousPriority, static_cast<IO_TASK_PRIORITY>(ucPriority));
        ePreviousPriority = static_cast<IO_TASK_PRIORITY>(ucPriority);
        uiBusyCount = uiDoOnRequeue;
    } else {
        DoForceLoad();
    }
    return uiBusyCount == 0;
}

bool BSQueuedResourceCollectionBase::TryCompleteTask() {
    unsigned char ucPriority = GetPriority();
    if (ucPriority < ePreviousPriority) {
        unsigned int uiDoOnRequeue = DoOnRequeue(ePreviousPriority, static_cast<IO_TASK_PRIORITY>(ucPriority));
        ePreviousPriority = static_cast<IO_TASK_PRIORITY>(ucPriority);
        uiBusyCount = uiDoOnRequeue;
    } else {
        DoForceLoad();
    }
    return uiBusyCount == 0;
}

void BSQueuedResourceCollectionBase::DoOnQueueMe() {
    DoRequestHandles();
    if (uiBusyCount != 0) {
        this->IncRefCount();
        pIOManager->AddTask(this);
        DoRegisterPostFlush();
    } else {
        eState = BS_TASK_STATE_COMPLETED;
    }
}

void BSQueuedResourceCollectionBase::DoOnCanceled() {}

void BSQueuedResourceCollectionBase::DoOnTaskFinished() {
    DoOnCollectionFinished();
}

void BSQueuedResourceCollectionBase::DoRequestHandles() {}

void BSQueuedResourceCollectionBase::DoOnCollectionFinished() {}
