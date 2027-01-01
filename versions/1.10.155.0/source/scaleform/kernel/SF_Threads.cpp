#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/kernel/sf_threads.local.h"

namespace Scaleform { void SemaphoreWaitableIncrement_SemaphoreWaitHandler(void *); }

namespace Scaleform {

void Waitable::CallWaitHandlers() {
    if (pHandlers)
        pHandlers->CallWaitHandlers();
}

Waitable_SingleWaitData::Waitable_SingleWaitData(Waitable *apWaitable, Event *apEvent) : pWaitable(apWaitable), pEvent(apEvent) {}

bool Waitable::IsSignaled() const {
    return true;
}

bool AcquireInterface::CanAcquire() {
    return true;
}

bool AcquireInterface::TryAcquire() {
    return true;
}

bool AcquireInterface::TryAcquireCommit() {
    return true;
}

bool AcquireInterface::TryAcquireCancel() {
    return true;
}

AcquireInterface_AcquireDesc::AcquireInterface_AcquireDesc(Waitable **apWaitable, unsigned int auiValue, Event *apEvent,
                                                           AcquireInterface **apAcquireInterface) : pWaitList(apWaitable),
                                                           WaitCount(auiValue), pEvent(apEvent), pAcquireList(apAcquireInterface) {}

AcquireInterface_AcquireList::~AcquireInterface_AcquireList() {
    if (pList != StaticList)
        Memory::pGlobalHeap->Free(pList);
}

int AcquireInterface_TryAcquireOne(Waitable **apWaitable, unsigned int auiValue) {
    for (unsigned int i = 0; i < auiValue; ++i) {
        AcquireInterface *pAcquireInterface = apWaitable[i]->GetAcquireInterface();
        if (pAcquireInterface->TryAcquire()) {
            pAcquireInterface->TryAcquireCommit();
            return i;
        }
    }
    return -1;
}

Event::Event(bool abValue, bool abValue2) : Waitable(abValue2), StateMutex(true, false) {
    State = abValue;
    Temporary = false;
}

Event::~Event() {}

void Event::ResetEvent() {
    StateMutex.DoLock();
    State = false;
    Temporary = false;
    StateMutex.Unlock();
}

bool Event::IsSignaled() const {
    return State;
}

AcquireInterface *Event::GetAcquireInterface() {
    if (this)
        return this;
    return 0;
}

bool Event::CanAcquire() {
    return IsSignaled();
}

bool Event::TryAcquire() {
    return IsSignaled();
}

bool Event::TryAcquireCancel() {
    return true;
}

Semaphore::Semaphore(int aiValue, bool abValue) : Waitable(abValue), ValueMutex(true, false) {
    MaxValue = aiValue;
    Value = 0;
}

Semaphore::~Semaphore() {}

int Semaphore::GetMaxValue() const {
    return MaxValue;
}

int Semaphore::GetValue() const {
    return Value;
}

int Semaphore::GetAvailable() const {
    return MaxValue - Value;
}

bool Semaphore::CanAcquire() {
    return (MaxValue - Value > 0) ? true : false;
}

bool Semaphore::TryAcquireCommit() {
    return true;
}

bool Semaphore::IsSignaled() const {
    return MaxValue - Value > 0;
}

AcquireInterface *Semaphore::GetAcquireInterface() {
    if (this)
        return this;
    return 0;
}

void SemaphoreWaitableIncrement::AddRef() {}

void SemaphoreWaitableIncrement::Release(unsigned int auiValue) {}

SemaphoreWaitableIncrement::~SemaphoreWaitableIncrement() {
    pSemaphore->RemoveWaitHandler(SemaphoreWaitableIncrement_SemaphoreWaitHandler, this);
}

bool SemaphoreWaitableIncrement::TryAcquireCommit() {
    return pSemaphore ? true : false;
}

bool SemaphoreWaitableIncrement::TryAcquireCancel() {
    if (!pSemaphore)
        return false;
    return pSemaphore->ReleaseSemaphore(Count);
}

AcquireInterface *SemaphoreWaitableIncrement::GetAcquireInterface() {
    if (this)
        return this;
    return 0;
}

}  // namespace Scaleform
