#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/kernel/sf_threads.local.h"

namespace Scaleform {

Waitable_SingleWaitData::Waitable_SingleWaitData(Waitable *apWaitable, Event *apEvent) : pWaitable(apWaitable), pEvent(apEvent) {}

AcquireInterface_AcquireDesc::AcquireInterface_AcquireDesc(Waitable **apWaitable, unsigned int auiValue, Event *apEvent, AcquireInterface **apAcquireInterface) : pWaitList(apWaitable), WaitCount(auiValue), pEvent(apEvent), pAcquireList(apAcquireInterface) {}

AcquireInterface_AcquireList::~AcquireInterface_AcquireList() {
    if (pList != StaticList)
        Memory::pGlobalHeap->Free(pList);
}

int Semaphore::GetMaxValue() const {
    return MaxValue;
}

int Semaphore::GetValue() const {
    return Value;
}

int Semaphore::GetAvailable() const {
    return MaxValue - Value;
}

}  // namespace Scaleform
