#include "scaleform/kernel/heapmh/heapmh_allocengine.h"
#include "scaleform/kernel/heapmh/heapmh_memoryheap.h"

namespace Scaleform {

void MemoryHeapMH::freeMem(HeapMH::PageMH *apPageMH, void *apBuffer, bool abValue) {
    pEngine->Free(apPageMH, apBuffer, abValue);
}

void MemoryHeapMH::freeMem(HeapMH::NodeMH *apNodeMH, void *apBuffer, bool abValue) {
    pEngine->Free(apNodeMH, apBuffer, abValue);
}

}  // namespace Scaleform
