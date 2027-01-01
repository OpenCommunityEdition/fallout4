#include <windows.h>
#include "bscore/memoryheap.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform {

void MemoryHeap::GetHeapInfo(MemoryHeap::HeapInfo *apHeapInfo) const {
    *apHeapInfo = Info;
}

void MemoryHeap::ReleaseOnFree(void *apBuffer) {
    pAutoRelease = apBuffer;
}

void MemoryHeap::AssignToCurrentThread() {
    OwnerThreadId = GetCurrentThreadId();
}

void MemoryHeap::UltimateCheck() {
    Memory::pGlobalHeap->ultimateCheck();
}

void MemoryHeap::CheckIntegrity() {
    Memory::pGlobalHeap->checkIntegrity();
}

void MemoryHeap::ReleaseCachedMem() {
    Memory::pGlobalHeap->releaseCachedMem();
}

int MemoryHeap::CheckRead(int aiValue) const {
    return aiValue + 1;
}

}  // namespace Scaleform
