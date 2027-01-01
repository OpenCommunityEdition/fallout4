#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/malloc/hkmallocallocator.h"

hkMemoryAllocator &hkContainerDefaultMallocAllocator::get(const void *apBuffer) {
    return *hkMallocAllocator::m_defaultMallocAllocator;
}
