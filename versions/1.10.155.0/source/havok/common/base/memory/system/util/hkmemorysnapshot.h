#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkMemoryAllocator;
class hkMemorySnapshot;
class hkOstream;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkMemorySnapshot {
public:
    enum StatusBits {
        STATUS_OVERHEAD,
        STATUS_USED,
        STATUS_UNUSED,
    };
    struct Allocation {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Allocation);
        hkBool operator==(const Allocation &) const;
        hkBool operator!=(const Allocation &) const;
        const void *m_start;
        int m_size;
        int m_sourceId;
        int m_traceId;
        hkEnum<StatusBits, signed char> m_status;
    };
    struct Provider {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Provider);
        char m_name[32];
        hkArrayBase<int> m_parentIndices;
    };
    typedef int TraceId;
    typedef int SourceId;
    typedef int ProviderId;
    typedef int AllocationId;
    typedef hkEnum<StatusBits, signed char> Status;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMemorySnapshot);
    hkMemorySnapshot(const hkMemorySnapshot &);
    hkMemorySnapshot(hkMemoryAllocator *);
    void setAllocator(hkMemoryAllocator *);
    void swap(hkMemorySnapshot &);
    void clear();
    ~hkMemorySnapshot();
    int addProvider(const char *, int);
    void addParentProvider(int, int);
    int addItem(int, hkEnum<StatusBits, signed char>, const void *, int);
    int addAllocation(int, const void *, int);
    int addUnused(int, const void *, int);
    int addOverhead(int, const void *, int);
    void setRouterWiring(int, int, int, int, int);
    void setCallStack(int, const unsigned __int64 *, int);
    const hkStackTracer::CallTree &getCallTree() const { return m_callTree; }
    void sort();
    const hkArrayBase<Allocation> &getAllocations() const { return m_allocations; }
    static void allocationDiff(const hkMemorySnapshot &, const hkMemorySnapshot &, hkArray<Allocation, hkContainerHeapAllocator> &, hkArray<Allocation, hkContainerHeapAllocator> &);
    void dumpAllocation(const Allocation &, hkOstream &) const;
protected:
    hkMemoryAllocator *m_mem;
    hkArrayBase<Allocation> m_allocations;
    hkArrayBase<Provider> m_providers;
    int m_routerWiring[5];
    hkStackTracer::CallTree m_callTree;
};
