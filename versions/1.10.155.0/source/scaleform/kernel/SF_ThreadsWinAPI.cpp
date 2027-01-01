#include <windows.h>
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/kernel/sf_threadswinapi.local.h"

namespace Scaleform {

Mutex_AreadyLockedAcquireInterface::Mutex_AreadyLockedAcquireInterface() : pMutex(0) {}

void Mutex_AreadyLockedAcquireInterface::AddRef() {}

void Mutex_AreadyLockedAcquireInterface::Release(unsigned int auiValue) {}

bool Mutex_AreadyLockedAcquireInterface::CanAcquire() {
    return true;
}

bool Mutex_AreadyLockedAcquireInterface::TryAcquire() {
    return pMutex->TryAcquire();
}

bool Mutex_AreadyLockedAcquireInterface::TryAcquireCommit() {
    return pMutex->TryAcquireCommit();
}

bool Mutex_AreadyLockedAcquireInterface::TryAcquireCancel() {
    return pMutex->TryAcquireCancel();
}

MutexImpl::~MutexImpl() {
    CloseHandle(hMutexOrSemaphore);
}

void MutexImpl::DoLock() {
    if (WaitForSingleObject(hMutexOrSemaphore, 0xFFFFFFFF) == 0)
        ++LockCount;
}

bool MutexImpl::TryLock() {
    if (WaitForSingleObject(hMutexOrSemaphore, 0) != 0)
        return false;
    ++LockCount;
    return true;
}

bool MutexImpl::IsLockedByAnotherThread(Mutex *apMutex) {
    if (LockCount != 0) {
        if (WaitForSingleObject(hMutexOrSemaphore, 0) == 0) {
            ++LockCount;
            Unlock(apMutex);
            return false;
        }
        return true;
    }
    return false;
}

bool MutexImpl::IsSignaled() const {
    return LockCount == 0;
}

void Mutex::DoLock() {
    pImpl->DoLock();
}

bool Mutex::TryLock() {
    return pImpl->TryLock();
}

void Mutex::Unlock() {
    pImpl->Unlock(this);
}

bool Mutex::IsSignaled() const {
    return pImpl->IsSignaled();
}

bool Mutex::TryAcquireCommit() {
    return true;
}

bool Mutex::TryAcquireCancel() {
    pImpl->Unlock(this);
    return true;
}

void WaitConditionImpl::ReleaseEvent(WaitConditionImpl::EventPoolEntry *apEventPoolEntry) {
    ResetEvent(apEventPoolEntry->hEvent);
    WaitConditionImpl::EventPoolEntry *pFreeEventList2 = pFreeEventList;
    apEventPoolEntry->pPrev = 0;
    apEventPoolEntry->pNext = pFreeEventList2;
    pFreeEventList = apEventPoolEntry;
}

void WaitConditionImpl::QueuePush(WaitConditionImpl::EventPoolEntry *apEventPoolEntry) {
    WaitConditionImpl::EventPoolEntry *pQueueTail2 = pQueueTail;
    if (pQueueTail2) {
        apEventPoolEntry->pPrev = pQueueTail2;
        pQueueTail->pNext = apEventPoolEntry;
        apEventPoolEntry->pNext = 0;
    } else {
        apEventPoolEntry->pPrev = pQueueTail2;
        apEventPoolEntry->pNext = pQueueTail2;
        pQueueHead = apEventPoolEntry;
    }
    pQueueTail = apEventPoolEntry;
}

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

WaitCondition::~WaitCondition() {
    WaitConditionImpl *pImpl2 = pImpl;
    if (pImpl2) {
        pImpl2->~WaitConditionImpl();
        Memory::pGlobalHeap->Free(pImpl2);
    }
}

bool WaitCondition::Wait(Mutex *apMutex, unsigned int auiValue) {
    return pImpl->Wait(apMutex, auiValue);
}

void WaitCondition::NotifyAll() {
    pImpl->NotifyAll();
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

Thread::~Thread() {
    if (ThreadHandle) {
        CloseHandle(ThreadHandle);
        ThreadHandle = 0;
    }
    ThreadHandle = 0;
}

int Thread::Run() {
    if (ThreadFunction)
        return ThreadFunction(this, UserHandle);
    return 0;
}

void Thread::OnExit() {}

void ThreadList::RemoveRunningThread(Thread *apThread) {
    pRunningThreads->removeThread(apThread);
}

void Thread::FinishAllThreads() {
    ThreadList::FinishAllThreads();
}

bool Thread::GetExitFlag() const {
    return ((ThreadFlags.Value >> 4) & 1) != 0;
}

bool Thread::IsFinished() const {
    return ((ThreadFlags.Value >> 1) & 1) != 0;
}

bool Thread::IsSuspended() const {
    return SuspendCount.Value > 0;
}

void Thread::CleanupSystemThread() {
    if (ThreadHandle) {
        CloseHandle(ThreadHandle);
        ThreadHandle = 0;
    }
}

void Thread::SetThreadName(const char *apString) {}

}  // namespace Scaleform
