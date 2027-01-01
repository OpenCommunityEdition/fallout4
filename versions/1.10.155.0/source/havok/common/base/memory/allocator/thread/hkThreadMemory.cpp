#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/memory/allocator/thread/hkthreadmemory.h"

namespace hkMemUtil { void memCpy(void *, const void *, int); }

void *hkThreadMemory::bufAlloc(int &arValue) {
    return blockAlloc(arValue);
}

void hkThreadMemory::bufFree(void *apBuffer, int aiValue) {
    blockFree(apBuffer, aiValue);
}

void *hkThreadMemory::bufRealloc(void *apBuffer, int aiValue, int &arValue) {
    void *pBlockAlloc = hkThreadMemory::blockAlloc(arValue);
    if (pBlockAlloc)
        hkMemUtil::memCpy(pBlockAlloc, apBuffer, arValue < aiValue ? arValue : aiValue);
    hkThreadMemory::blockFree(apBuffer, aiValue);
    return pBlockAlloc;
}

void hkThreadMemory::blockAllocBatch(void **ptrsOut, int numPtrs, int blockSize) {
    if (blockSize <= 8192) {
        for (int index = 0; index < numPtrs; ++index)
            ptrsOut[index] = blockAlloc(blockSize);
        return;
    }
    m_memory->blockAllocBatch(ptrsOut, numPtrs, blockSize);
}

void hkThreadMemory::blockFreeBatch(void **ptrsIn, int numPtrs, int blockSize) {
    if (blockSize <= 8192) {
        for (int index = 0; index < numPtrs; ++index)
            blockFree(ptrsIn[index], blockSize);
        return;
    }
    m_memory->blockFreeBatch(ptrsIn, numPtrs, blockSize);
}

void hkThreadMemory::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &u) const {
    u.m_allocated = -1;
    u.m_inUse = -1;
    u.m_peakInUse = -1;
    __int64 available = 0;
    for (int i = 0; i < 17; ++i)
        available += m_free_list[i].m_numElem * m_row_to_size_lut[i];
    u.m_available = available;
    u.m_totalAvailable = -1;
    u.m_largestBlock = -1;
}

unsigned __int64 hkThreadMemory::getCachedSizeUnchecked() {
    int totalSize = 0;
    for (int i = 0; i < 17; ++i)
        totalSize += m_free_list[i].m_numElem * m_row_to_size_lut[i];
    return totalSize;
}

void hkThreadMemory::setMemory(hkMemoryAllocator *apMemoryAllocator, int aiValue) {
    if (apMemoryAllocator) {
        m_memory = apMemoryAllocator;
        m_maxNumElemsOnFreeList = aiValue;
    } else {
        m_memory = 0;
    }
}

void hkThreadMemory::releaseCachedMemory() {
    for (int index = 16; index >= 0; --index) {
        if (m_free_list[index].m_numElem)
            clearRow(index);
    }
}

int hkThreadMemory::getAllocatedSize(const void *apBuffer, int aiValue) const {
    return m_memory->getAllocatedSize(apBuffer, aiValue <= 0x2000 ? m_row_to_size_lut[aiValue <= 640 ?
        m_small_size_to_row_lut[aiValue + 15 >> 4] : m_large_size_to_row_lut[aiValue - 1 >> 10]] : aiValue);
}
