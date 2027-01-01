#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/kernel/sf_threadswinapi.local.h"

namespace Scaleform {

Mutex_AreadyLockedAcquireInterface::Mutex_AreadyLockedAcquireInterface() : pMutex(0) {}

void WaitConditionImpl::QueueFindAndRemove(WaitConditionImpl::EventPoolEntry *apEventPoolEntry) {
    for (WaitConditionImpl::EventPoolEntry *pQueueHead2 = pQueueHead; pQueueHead2; pQueueHead2 = pQueueHead2->pNext) {
        if (pQueueHead2 == apEventPoolEntry) {
            if (apEventPoolEntry->pPrev)
                apEventPoolEntry->pPrev->pNext = apEventPoolEntry->pNext;
            else
                pQueueHead = apEventPoolEntry->pNext;
            if (apEventPoolEntry->pNext)
                apEventPoolEntry->pNext->pPrev = apEventPoolEntry->pPrev;
            else
                pQueueTail = apEventPoolEntry->pPrev;
            return;
        }
    }
}

void Thread::Init(const Thread::CreateParams &arCreateParams) {
    ThreadFlags.Value = 0;
    ThreadHandle = 0;
    IdValue = 0;
    ExitCode = 0;
    SuspendCount.Value = 0;
    StackSize = arCreateParams.stackSize;
    Processor = arCreateParams.processor;
    Priority = arCreateParams.priority;
    ThreadFunction = arCreateParams.threadFunction;
    UserHandle = arCreateParams.userHandle;
    if (arCreateParams.initialState != NotRunning)
        Start(arCreateParams.initialState);
}

void ThreadList::RemoveRunningThread(Thread *apThread) {
    pRunningThreads->removeThread(apThread);
}

bool Thread::GetExitFlag() const {
    return ((ThreadFlags.Value >> 4) & 1) != 0;
}

bool Thread::IsFinished() const {
    return ((ThreadFlags.Value >> 1) & 1) != 0;
}

}  // namespace Scaleform
