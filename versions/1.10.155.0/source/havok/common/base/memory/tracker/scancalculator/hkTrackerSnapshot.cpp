#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/malloc/hkmallocallocator.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshot.h"
#include "havok/source/common/base/container/array/hkarray.h"

extern hkMallocAllocator s_malloc;

hkTrackerSnapshot::hkTrackerSnapshot() : m_mem(&s_malloc), m_rawSnapshot(0) {}

hkTrackerSnapshot::hkTrackerSnapshot(hkMemoryAllocator *apMemoryAllocator) : m_mem(apMemoryAllocator), m_rawSnapshot(0) {}

hkTrackerSnapshot::hkTrackerSnapshot(const hkTrackerSnapshot &arTrackerSnapshot) : m_mem(arTrackerSnapshot.m_mem),
                                     m_rawSnapshot(arTrackerSnapshot.m_rawSnapshot) {
    m_classAllocations._append(*m_mem, &arTrackerSnapshot.m_classAllocations[0], arTrackerSnapshot.m_classAllocations.getSize());
}
