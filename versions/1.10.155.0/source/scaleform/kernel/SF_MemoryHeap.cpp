#include "bscore/memoryheap.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform {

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
