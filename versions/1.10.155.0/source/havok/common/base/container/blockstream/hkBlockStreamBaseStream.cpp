#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"

namespace hkBlockStreamBase {

void Stream::initBlockStream(hkThreadLocalBlockStreamAllocator *apThreadLocalBlockStreamAllocator, bool abValue) {
    hkBlockStreamAllocator *pBlockStreamAllocator = apThreadLocalBlockStreamAllocator->m_blockStreamAllocator;
    m_numTotalElements = 0;
    m_allocator = pBlockStreamAllocator;
    m_partiallyFreed = false;
    m_zeroNewBlocks = abValue;
    blockAlloc(apThreadLocalBlockStreamAllocator);
}

void Stream::checkConsistency() const {}

void Stream::checkConsistencyOfRange(const Range &arRange) {}

void Stream::checkConsistencyWithGrid(const Range *apRange, int aiValue, int aiValue2, bool abValue) const {}

void Stream::checkConsistencyWithSortedRanges(const Range *apRange, int aiValue, int aiValue2, bool abValue) const {}

}  // namespace hkBlockStreamBase
