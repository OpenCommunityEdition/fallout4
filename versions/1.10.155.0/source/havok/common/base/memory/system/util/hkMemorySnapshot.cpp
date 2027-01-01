#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkMemorySnapshot::hkMemorySnapshot(hkMemoryAllocator *a) : m_mem(a), m_callTree(a) {
}

hkMemorySnapshot::hkMemorySnapshot(const hkMemorySnapshot &rhs) : m_mem(rhs.m_mem), m_callTree(rhs.m_callTree) {
    m_allocations._append(*m_mem, rhs.m_allocations.begin(), rhs.m_allocations.getSize());
    for (int i = 0; i < rhs.m_providers.getSize(); ++i) {
        Provider &rProvider = m_providers._expandOne(*m_mem);
        hkString::strNcpy(rProvider.m_name, rhs.m_providers[i].m_name, 32);
        rProvider.m_parentIndices._append(*m_mem, rhs.m_providers[i].m_parentIndices.begin(), rhs.m_providers[i].m_parentIndices.getSize());
    }
}

void hkMemorySnapshot::setAllocator(hkMemoryAllocator *apArg2) {
    m_mem = apArg2;
    m_callTree.init(apArg2);
}

hkMemorySnapshot::~hkMemorySnapshot() {
    clear();
}

void hkMemorySnapshot::setCallStack(int aiValue, const unsigned __int64 *apValue, int aiValue2) {
    m_allocations[aiValue].m_traceId = m_callTree.insertCallStack(apValue, aiValue2);
}

void hkMemorySnapshot::setRouterWiring(int aiValue, int aiValue2, int aiValue3, int aiValue4, int aiValue5) {
    m_routerWiring[0] = aiValue;
    m_routerWiring[1] = aiValue2;
    m_routerWiring[3] = aiValue4;
    m_routerWiring[2] = aiValue3;
    m_routerWiring[4] = aiValue5;
}

void hkMemorySnapshot::allocationDiff(const hkMemorySnapshot &before, const hkMemorySnapshot &after,
    hkArray<hkMemorySnapshot::Allocation, hkContainerHeapAllocator> &removed, hkArray<hkMemorySnapshot::Allocation,
    hkContainerHeapAllocator> &added) {
    removed.clear();
    added.clear();
    const Allocation *a = before.m_allocations.begin();
    const Allocation *b = after.m_allocations.begin();
    const Allocation *aEnd = before.m_allocations.end();
    const Allocation *bEnd = after.m_allocations.end();
    while (a < aEnd && b < bEnd) {
        if (a->m_start == b->m_start && a->m_size == b->m_size && a->m_sourceId == b->m_sourceId
            && a->m_status.val() == b->m_status.val()) {
            ++a;
            ++b;
        } else if (a->m_start == b->m_start) {
            removed.pushBack(*a);
            added.pushBack(*b);
            ++a;
            ++b;
        } else if (a->m_start < b->m_start) {
            removed.pushBack(*a);
            ++a;
        } else {
            added.pushBack(*b);
            ++b;
        }
    }
    while (a < aEnd)
        removed.pushBack(*a++);
    while (b < bEnd)
        added.pushBack(*b++);
}
