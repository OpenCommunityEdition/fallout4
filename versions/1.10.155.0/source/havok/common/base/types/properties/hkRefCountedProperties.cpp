#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"

hkRefCountedProperties::hkRefCountedProperties() {}

hkRefCountedProperties::hkRefCountedProperties(const hkRefCountedProperties &arRefCountedProperties) {
    m_entries._append(hkContainerHeapAllocator::s_alloc, &arRefCountedProperties.m_entries[0], arRefCountedProperties.m_entries.getSize());
}

hkRefCountedProperties::hkRefCountedProperties(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_entries(aFinishLoadedObjectFlag) {}
