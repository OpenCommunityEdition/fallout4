#include "scaleform/src/kernel/heappt/heappt_sysallocmapper.h"

namespace Scaleform {

unsigned __int64 SysAllocMapper::getEndBit(unsigned __int64 aiValue) const {
    return aiValue - (PageSize - 1 + (aiValue - 1 + PageSize * 8 >> PageShift + 3) & ~(PageSize - 1)) >> PageShift;
}

bool SysAllocMapper::inRange(const unsigned char *apValue, const SysAllocMapper::Segment *apSegment) const {
    return apValue >= apSegment->Memory && apValue < &apSegment->Memory[SegmSize];
}

}  // namespace Scaleform
