#include "scaleform/kernel/heappt/heappt_allocengine.h"
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace HeapPT {

void AllocEngine::compilerAsserts() {}

AllocEngine::~AllocEngine() {
    FreeAll();
}

unsigned __int64 AllocEngine::SetLimit(unsigned __int64 aiValue) {
    unsigned __int64 uiCalcDynaSize = calcDynaSize();
    Limit = (aiValue - 1 + uiCalcDynaSize) / uiCalcDynaSize * uiCalcDynaSize;
    return Limit;
}

unsigned __int64 AllocEngine::GetUsableSize(Heap::HeapSegment *apHeapSegment, const void *apBuffer) {
    if (apHeapSegment->SegType <= 7)
        return static_cast<unsigned __int64>(apHeapSegment->SegType + 1) << MinAlignShift;
    if (apHeapSegment->SegType == 10)
        return Allocator.GetUsableSize(apHeapSegment, apBuffer);
    return apHeapSegment->DataSize;
}

unsigned __int64 AllocEngine::GetFootprint() const {
    return Footprint;
}

void AllocEngine::ReleaseCachedMem() {
    if (pCachedBSeg && pCachedBSeg->UseCount == 0) {
        Allocator.ReleaseSegment(pCachedBSeg);
        freeSegment(pCachedBSeg);
    }
    if (pCachedTSeg && pCachedTSeg->UseCount == 0)
        freeSegmentTiny(pCachedTSeg);
    pCachedBSeg = 0;
    pCachedTSeg = 0;
}

}}  // namespace Scaleform::HeapPT
