#include "scaleform/kernel/heappt/heappt_allocbitset1.h"
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace HeapPT {

void AllocBitSet1::ReleaseSegment(Heap::HeapSegment *apHeapSegment) {
    Bin.Pull(apHeapSegment->pData);
}

}}  // namespace Scaleform::HeapPT
