#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

namespace hkMemUtil { void memCpy(void *, const void *, int); }

void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned __int64 aiValue) {}

hkMemoryAllocator::~hkMemoryAllocator() {}

void *hkMemoryAllocator::bufAlloc(int &arValue) {
    return blockAlloc(arValue);
}

void hkMemoryAllocator::bufFree(void *apBuffer, int aiValue) {
    blockFree(apBuffer, aiValue);
}

void *hkMemoryAllocator::bufRealloc(void *apBuffer, int aiValue, int &arValue) {
    void *pBufAlloc = bufAlloc(arValue);
    if (pBufAlloc)
        hkMemUtil::memCpy(pBufAlloc, apBuffer, aiValue < arValue ? aiValue : arValue);
    bufFree(apBuffer, aiValue);
    return pBufAlloc;
}

void hkMemoryAllocator::blockAllocBatch(void **ptrsOut, int numPtrs, int blockSize) {
    for (int i = 0; i < numPtrs; ++i)
        ptrsOut[i] = blockAlloc(blockSize);
}
