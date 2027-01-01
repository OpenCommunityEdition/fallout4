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

void hkThreadMemory::setMemory(hkMemoryAllocator *apMemoryAllocator, int aiValue) {
    if (apMemoryAllocator) {
        m_memory = apMemoryAllocator;
        m_maxNumElemsOnFreeList = aiValue;
    } else {
        m_memory = 0;
    }
}

int hkThreadMemory::getAllocatedSize(const void *apBuffer, int aiValue) const {
    return m_memory->getAllocatedSize(apBuffer, aiValue <= 0x2000 ? m_row_to_size_lut[aiValue <= 640 ?
        m_small_size_to_row_lut[aiValue + 15 >> 4] : m_large_size_to_row_lut[aiValue - 1 >> 10]] : aiValue);
}
