#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkFixedBlockStreamAllocator::freeAllRemainingAllocations() {
    if (m_freeList.getSize() != m_capacity)
        rebuildFreelist();
}

void hkFixedBlockStreamAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {
    arMemoryStatistics.m_allocated = getCapacity();
    arMemoryStatistics.m_inUse = getBytesUsed();
    arMemoryStatistics.m_peakInUse = getMaxBytesUsed();
    int iBytesUsed = getBytesUsed();
    arMemoryStatistics.m_largestBlock = 0x1000;
    arMemoryStatistics.m_available = arMemoryStatistics.m_allocated - iBytesUsed;
    arMemoryStatistics.m_totalAvailable = arMemoryStatistics.m_available;
}
