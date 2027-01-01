#include "scaleform/kernel/heappt/heappt_bookkeeper.h"
#include "scaleform/kernel/heappt/heappt_pagetable.h"
#include "scaleform/kernel/sf_heaptypes.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { namespace HeapPT { extern PageTable *GlobalPageTable; } }

namespace Scaleform { namespace HeapPT {

void Bookkeeper::freeSegment(Heap::HeapSegment *apHeapSegment) {
    Allocator.ReleaseSegment(apHeapSegment);
    apHeapSegment->pPrev->pNext = apHeapSegment->pNext;
    apHeapSegment->pNext->pPrev = apHeapSegment->pPrev;
    GlobalPageTable->UnmapRange(apHeapSegment, apHeapSegment->SelfSize);
    Footprint -= apHeapSegment->SelfSize;
    pSysAlloc->Free(apHeapSegment, apHeapSegment->SelfSize, 0x1000);
}

}}  // namespace Scaleform::HeapPT
