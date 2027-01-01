#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkLifoAllocator::Implementation::Implementation() : m_numExternalAllocations(0) {}

hkLifoAllocator::hkLifoAllocator(int aiValue) : m_impl(0), m_slabSize(aiValue) {}

void *hkLifoAllocator::blockAlloc(int numBytesIn) {
    char *cur = static_cast<char *>(m_cur);
    int aligned = numBytesIn + 15 & -16;
    char *newCur = &cur[aligned];
    if (aligned > m_slabSize || newCur > m_end)
        return allocateFromNewSlab(aligned);
    m_cur = newCur;
    return cur;
}

bool hkLifoAllocator::isEmpty() const {
    return m_impl->m_nonLifoFrees.getSize() == 0 && m_impl->m_slabPtrs.getSize() <= 1;
}

int hkLifoAllocator::numExternalAllocations() const {
    return m_impl->m_numExternalAllocations;
}
