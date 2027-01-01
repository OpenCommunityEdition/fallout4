#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/malloc/hkmallocallocator.h"
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshot.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"

extern hkMallocAllocator s_malloc;

hkTrackerSnapshot::hkTrackerSnapshot() : m_mem(&s_malloc), m_rawSnapshot(0) {}

hkTrackerSnapshot::hkTrackerSnapshot(hkMemoryAllocator *apMemoryAllocator) : m_mem(apMemoryAllocator), m_rawSnapshot(0) {}

hkTrackerSnapshot::hkTrackerSnapshot(const hkTrackerSnapshot &arTrackerSnapshot) : m_mem(arTrackerSnapshot.m_mem),
                                     m_rawSnapshot(arTrackerSnapshot.m_rawSnapshot) {
    m_classAllocations._append(*m_mem, &arTrackerSnapshot.m_classAllocations[0], arTrackerSnapshot.m_classAllocations.getSize());
}

const hkMemorySnapshot::Allocation *hkTrackerSnapshot::findAllocationForClassAllocation(const hkDefaultMemoryTracker::ClassAlloc &classAlloc) {
    const hkMemorySnapshot::Allocation *base = m_rawSnapshot.getAllocations().begin();
    int num = m_rawSnapshot.getAllocations().getSize();
    for (;;) {
        if (num <= 0)
            return 0;
        const char *ws = static_cast<const char *>(classAlloc.m_ptr);
        const char *we = &ws[classAlloc.m_size];
        int half = num / 2;
        const hkMemorySnapshot::Allocation *a = &base[half];
        const char *as = static_cast<const char *>(a->m_start);
        if (we < as) {
            num = half;
        } else {
            if (ws < &as[a->m_size]) {
                if (ws < as || we > &as[a->m_size])
                    return 0;
                return a;
            }
            num += -1 - half;
            base = &base[half + 1];
        }
    }
}
