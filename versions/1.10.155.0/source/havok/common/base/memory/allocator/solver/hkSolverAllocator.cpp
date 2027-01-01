#include "havok/source/common/base/memory/allocator/solver/hksolverallocator.h"

hkSolverAllocator::~hkSolverAllocator() {}

void *hkSolverAllocator::blockAlloc(int aiValue) {
    if (aiValue != 0) {
        int iValue = aiValue + 127 & ~0x7F;
        return allocate(iValue, true);
    }
    return 0;
}

void hkSolverAllocator::blockFree(void *apBuffer, int aiValue) {
    if (apBuffer && aiValue != 0)
        bufFree(apBuffer, aiValue + 127 & ~0x7F);
}

void *hkSolverAllocator::bufAlloc(int &arValue) {
    return allocate(arValue, false);
}

bool hkSolverAllocator::canAllocSingleBlock(int numBytes) {
    return numBytes <= static_cast<int>(m_bufferEnd - m_bufferStart);
}
