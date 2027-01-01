#include <intrin.h>
#include <stdlib.h>
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/malloc/hkmallocallocator.h"



void hkMallocAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {
    arMemoryStatistics.m_allocated = m_currentUsed;
    arMemoryStatistics.m_peakInUse = m_peakUse;
}

void hkMallocAllocator::resetPeakMemoryStatistics() {
    m_peakUse = m_currentUsed;
}

int hkMallocAllocator::getAllocatedSize(const void *apBuffer, int aiValue) const {
    return aiValue;
}
