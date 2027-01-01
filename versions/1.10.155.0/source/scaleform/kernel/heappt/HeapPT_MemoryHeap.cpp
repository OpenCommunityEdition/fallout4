#include "scaleform/kernel/heappt/heappt_allocengine.h"
#include "scaleform/kernel/heappt/heappt_memoryheap.h"

namespace Scaleform {

void *MemoryHeapPT::reallocMem(Heap::HeapSegment *apHeapSegment, void *apBuffer, unsigned __int64 aiValue) {
    return pEngine->Realloc(apHeapSegment, apBuffer, aiValue);
}

}  // namespace Scaleform
