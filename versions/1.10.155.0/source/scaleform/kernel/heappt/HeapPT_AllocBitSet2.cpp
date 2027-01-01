#include "scaleform/kernel/heappt/heappt_allocbitset2.h"
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace HeapPT {

void AllocBitSet2::ReleaseSegment(Heap::HeapSegment *apHeapSegment) {
    Bin.Pull(apHeapSegment->pData);
}

}}  // namespace Scaleform::HeapPT
