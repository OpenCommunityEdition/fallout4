#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkLifoAllocator::Implementation::Implementation() : m_numExternalAllocations(0) {}

hkLifoAllocator::hkLifoAllocator(int aiValue) : m_impl(0), m_slabSize(aiValue) {}

bool hkLifoAllocator::isEmpty() const {
    return m_impl->m_nonLifoFrees.getSize() == 0 && m_impl->m_slabPtrs.getSize() <= 1;
}

int hkLifoAllocator::numExternalAllocations() const {
    return m_impl->m_numExternalAllocations;
}
