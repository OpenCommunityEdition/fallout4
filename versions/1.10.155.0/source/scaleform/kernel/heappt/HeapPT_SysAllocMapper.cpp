#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/src/kernel/heappt/heappt_sysallocmapper.h"

namespace Scaleform { namespace Alg { unsigned char UpperBit(unsigned __int64); } }

namespace Scaleform {

SysAllocMapper::SysAllocMapper(SysMemMapper *apSysMemMapper, unsigned __int64 aiValue, unsigned __int64 aiValue2, bool abValue) :
                               pMapper(apSysMemMapper), PageSize(0), SegmSize(aiValue), Granularity(aiValue2 != 0 ? aiValue2 : 1),
                               Footprint(0), NumSegments(0), LastSegment(0xFFFFFFFFFFFFFFFF), BestFit(abValue), LastUsed(0) {
    unsigned __int64 uiPageSize = apSysMemMapper->GetPageSize();
    PageSize = uiPageSize;
    unsigned char ucUpperBit = Alg::UpperBit(uiPageSize);
    Footprint = 0;
    NumSegments = 0;
    PageShift = ucUpperBit;
    LastSegment = 0xFFFFFFFFFFFFFFFF;
    Granularity = ~(uiPageSize - 1) & (Granularity - 1 + uiPageSize);
}

void SysAllocMapper::GetInfo(SysAllocPaged::Info *apInfo) const {
    apInfo->MinAlign = PageSize;
    apInfo->MaxAlign = 0;
    unsigned __int64 uiGranularity = Granularity;
    apInfo->HasRealloc = true;
    apInfo->Granularity = uiGranularity <= 0x1000 ? 0 : uiGranularity;
}

unsigned __int64 SysAllocMapper::getEndBit(unsigned __int64 aiValue) const {
    return aiValue - (PageSize - 1 + (aiValue - 1 + PageSize * 8 >> PageShift + 3) & ~(PageSize - 1)) >> PageShift;
}

bool SysAllocMapper::inRange(const unsigned char *apValue, const SysAllocMapper::Segment *apSegment) const {
    return apValue >= apSegment->Memory && apValue < &apSegment->Memory[SegmSize];
}

void *SysAllocMapper::Alloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    unsigned __int64 uiValue = aiValue2 < PageSize ? PageSize : aiValue2;
    void *pAllocMem = allocMem(aiValue - 1 + uiValue & ~(uiValue - 1), uiValue);
    if (!pAllocMem) {
        if (!reserveSegment(aiValue - 1 + uiValue & ~(uiValue - 1)))
            return 0;
        return allocMem(aiValue - 1 + uiValue & ~(uiValue - 1), uiValue);
    }
    return pAllocMem;
}

bool SysAllocMapper::Free(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    unsigned __int64 uiValue = aiValue2 < PageSize ? PageSize : aiValue2;
    unsigned __int64 uiFreeMem = freeMem(apBuffer, aiValue - 1 + uiValue & ~(uiValue - 1));
    if (Segments[uiFreeMem].PageCount == 0)
        releaseSegment(uiFreeMem);
    return true;
}

}  // namespace Scaleform
