#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkFixedBlockStreamAllocator::hkFixedBlockStreamAllocator(int apArg2) : m_criticalSection(4000), m_capacity(0), m_dontDeallocate('\0'),
    m_enableAllocationTimerInfo('\0') {
    m_blocks = 0;
    if (apArg2)
        init(apArg2);
}

void hkFixedBlockStreamAllocator::rebuildFreelist() {
    m_freeList.setSize(m_capacity);
    int i = 0;
    for (int j = m_capacity - 1; j >= 0; --j) {
        hkBlockStreamBase::Block *block = &m_blocks[j];
        block->m_allocator = this;
        m_freeList[i++] = block;
    }
    m_minFreeListSize = m_freeList.getSize();
}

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
