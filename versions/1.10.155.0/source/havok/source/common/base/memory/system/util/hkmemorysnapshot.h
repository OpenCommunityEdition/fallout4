#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkBool;
class hkMemoryAllocator;
class hkMemorySnapshot;
class hkOstream;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkMemorySnapshot {
public:
    enum StatusBits {
        STATUS_OVERHEAD,
        STATUS_USED,
        STATUS_UNUSED,
    };
    struct Allocation {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool operator==(const hkMemorySnapshot::Allocation &) const;
        hkBool operator!=(const hkMemorySnapshot::Allocation &) const;
        const void * m_start;  // 0x0
        int m_size;  // 0x8
        int m_sourceId;  // 0xc
        int m_traceId;  // 0x10
        hkEnum<hkMemorySnapshot::StatusBits, signed char> m_status;  // 0x14
    };
    struct Provider {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        char m_name[32];  // 0x0
        hkArrayBase<int> m_parentIndices;  // 0x20
    };
    typedef int TraceId;
    typedef int SourceId;
    typedef int ProviderId;
    typedef int AllocationId;
    typedef hkEnum<hkMemorySnapshot::StatusBits, signed char> Status;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemorySnapshot(const hkMemorySnapshot &);
    hkMemorySnapshot(hkMemoryAllocator *);
    void setAllocator(hkMemoryAllocator *);
    void swap(hkMemorySnapshot &);
    void clear();
    ~hkMemorySnapshot();
    int addProvider(const char *, int);
    void addParentProvider(int, int);
    int addItem(int, hkEnum<hkMemorySnapshot::StatusBits, signed char>, const void *, int);
    int addAllocation(int, const void *, int);
    int addUnused(int, const void *, int);
    int addOverhead(int, const void *, int);
    void setRouterWiring(int, int, int, int, int);
    void setCallStack(int, const unsigned __int64 *, int);
    const hkStackTracer::CallTree & getCallTree() const;
    void sort();
    const hkArrayBase<hkMemorySnapshot::Allocation> & getAllocations() const;
    static void allocationDiff(const hkMemorySnapshot &, const hkMemorySnapshot &, hkArray<hkMemorySnapshot::Allocation, hkContainerHeapAllocator> &, hkArray<hkMemorySnapshot::Allocation, hkContainerHeapAllocator> &);
    void dumpAllocation(const hkMemorySnapshot::Allocation &, hkOstream &) const;
protected:
    hkMemoryAllocator * m_mem;  // 0x0
    hkArrayBase<hkMemorySnapshot::Allocation> m_allocations;  // 0x8
    hkArrayBase<hkMemorySnapshot::Provider> m_providers;  // 0x18
    int m_routerWiring[5];  // 0x28
    hkStackTracer::CallTree m_callTree;  // 0x40
};
