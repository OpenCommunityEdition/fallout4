#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <atomic>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141a7c610
// hkMemorySnapshot::hkMemorySnapshot   hkmemorysnapshot.cpp:28
namespace f4m_141a7c620 {
class hkMemoryAllocator;

template<typename T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node;

        CallTree(hkMemoryAllocator* a) : m_allocator(a), m_rootNode(-1), m_firstFreeNode(-1) {}

        hkArrayBase<Node>  m_nodes;
        hkMemoryAllocator* m_allocator;
        int                m_rootNode;
        int                m_firstFreeNode;
    };
};

class hkMemorySnapshot
{
public:
    struct Allocation;
    struct Provider;

    hkMemorySnapshot(hkMemoryAllocator* a);

    hkMemoryAllocator*        m_mem;
    hkArrayBase<Allocation>   m_allocations;
    hkArrayBase<Provider>     m_providers;
    int                       m_routerWiring[5];
    hkStackTracer::CallTree   m_callTree;
};

// src: PC_PDB_2019 0x141a7c620
hkMemorySnapshot::hkMemorySnapshot(hkMemoryAllocator* a)
    : m_mem(a)
    , m_callTree(a)
{
}
}   // namespace f4m_141a7c620

// @f4 0x141a7c660
// hkMemorySnapshot::hkMemorySnapshot   hkmemorysnapshot.cpp:33
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a7c670 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Havok's string helpers.  src: modding community (Buffout 4 PDB)
namespace hkString {
    // src: PC_PDB_2019 (bound name)
    void strNcpy(char* dst, const char* src, int n);
}

// Havok's dynamic array without an allocator of its own.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T* begin() const { return m_data; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* data, int size);
    // Adds one default-constructed element.  src: reasoned
    HK_FORCE_INLINE T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        new (m_data + m_size) T();
        return m_data[m_size++];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Records the call stacks of allocations.  src: PC_PDB_2019 (class name)
class hkStackTracer {
public:
    // A tree of the recorded call stacks.  src: PC_PDB_2019 (class name)
    class CallTree {
    public:
        // src: PC_PDB_2019 (bound name)
        CallTree(const CallTree& rhs);
        // The nodes, the allocator and the free list (0x20 bytes).  src: reasoned
        uint64_t pad00[4];
    };
};

// A copy of the state of the memory system at one moment.  src: PC_PDB_2019 (class name, field names and types of 0x141a7c670)
class hkMemorySnapshot {
public:
    // One recorded allocation.  src: PC_PDB_2019 (class name)
    struct Allocation;
    // One allocator that gives memory, with the allocators it takes memory from.  src: reasoned
    struct Provider {
        char m_name[32];
        hkArrayBase<int> m_parentIndices;
    };

    hkMemorySnapshot(const hkMemorySnapshot& rhs);

    hkMemoryAllocator* m_mem;
    hkArrayBase<Allocation> m_allocations;
    hkArrayBase<Provider> m_providers;
    // Which provider each router allocator uses.  src: PC_PDB_2019 (field name and size)
    int m_routerWiring[5];
    hkStackTracer::CallTree m_callTree;
};

// src: PC_PDB_2019 0x141a7c670
hkMemorySnapshot::hkMemorySnapshot(const hkMemorySnapshot& rhs)
    : m_mem(rhs.m_mem), m_callTree(rhs.m_callTree)
{
    m_allocations._append(*m_mem, rhs.m_allocations.begin(), rhs.m_allocations.getSize());
    const hkArrayBase<Provider>& providers = rhs.m_providers;
    for (int i = 0; i < providers.getSize(); i++) {
        Provider& p = m_providers._expandOne(*m_mem);
        hkString::strNcpy(p.m_name, providers[i].m_name, sizeof(p.m_name));
        p.m_parentIndices._append(*m_mem, providers[i].m_parentIndices.begin(),
                                  providers[i].m_parentIndices.getSize());
    }
}
}   // namespace f4m_141a7c670
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a7c7b0
// hkMemorySnapshot::setAllocator   hkmemorysnapshot.cpp:44
namespace f4m_141a7c7c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};


void hkMemorySnapshot_setAllocator(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    apArg1->m50 = apArg2;
}
}   // namespace f4m_141a7c7c0

// @f4 0x141a7c7c0
// hkMemorySnapshot::swap   hkmemorysnapshot.cpp:50
namespace f4m_141a7c7d0 {
void hkStackTracer_CallTree_swap(void* destination, void* source);
void hkString_memCpy(void* destination, void* source, uint32_t size);

struct SubObject_141a7c7d0 {
    uint64_t unk00;                            
};

struct State_141a7c7d0 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint32_t unk10;                            
    uint32_t unk14;                            
    uint64_t unk18;                            
    uint32_t unk20;                            
    uint32_t unk24;                            
    uint8_t unk28[0x14];                       
    SubObject_141a7c7d0 unk40;                 
};

void hkMemorySnapshot_swap(State_141a7c7d0* dest, State_141a7c7d0* source)
{
    dest->unk00 = source->unk00;
    uint64_t saved08 = source->unk08;
    uint32_t saved14 = source->unk14;
    uint32_t saved10 = source->unk10;
    source->unk00 = 0;
    dest->unk08 = saved08;
    dest->unk14 = saved14;
    dest->unk10 = saved10;
    source->unk08 = 0;
    source->unk10 = 0;
    source->unk14 = 0x80000000;

    uint32_t saved24 = (&source->unk24)[0];
    uint32_t saved20 = source->unk20;
    uint64_t saved18 = (&source->unk18)[0];
    dest->unk18 = saved18;
    dest->unk20 = saved20;
    dest->unk24 = saved24;

    SubObject_141a7c7d0* srcSub = &source->unk40;
    SubObject_141a7c7d0* dstSub = &dest->unk40;
    source->unk18 = 0;
    source->unk20 = 0;
    source->unk24 = 0x80000000;
    hkStackTracer_CallTree_swap(dstSub, srcSub);

    uint8_t* srcArray = source->unk28;
    uint8_t* dstArray = dest->unk28;
    hkString_memCpy(dstArray, srcArray, 0x14);
}
}   // namespace f4m_141a7c7d0

// @f4 0x141a7c860
// hkMemorySnapshot::clear   hkmemorysnapshot.cpp:61
namespace f4m_141a7c870 {
struct VolAt___int64 { volatile __int64 v; }; struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64, int);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(__int64, int);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(__int64, int);
};


void hkMemorySnapshot_clear(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    unsigned int v1012;

    __int64 v1014;
    unsigned int v1015;
    __int64 v1002;
    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1033;
    ;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    unsigned int v1059;
    unsigned int v1060;
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (unsigned int)(*(int*)((char*)(v1007) + 20));
    *(int*)((char*)(v1007) + 16) = (int)((unsigned int)(v1009));
    if ((int)(v1010) >= (int)0) {
        v1011 = (__int64)(((VolAt___int64*)((char*)(v1008)))->v);
        v1012 = (unsigned int)(v1010 & (unsigned int)1073741823);

        v1014 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        v1015 = (unsigned int)(((unsigned int)(v1012 * (unsigned int)3)) << (unsigned char)3);
        v1002 = (__int64)(*(__int64(**)(__int64, __int64, int))((char*)(v1011) + 32))(v1008, (__int64)(v1014), (int)((int)(v1015)));
    }
    *(__int64*)((char*)(v1007) + 8) = (__int64)(v1009);
    *(int*)((char*)(v1007) + 20) = (int)((int)((-2147483647 - 1)));
    v1028 = (unsigned int)((unsigned int)(v1009));
    if ((int)*(int*)((char*)(v1007) + 32) > (int)((unsigned int)(v1009))) {
        v1029 = (__int64)(v1009);
        do {
            v1030 = (__int64)(*(__int64*)((char*)(v1007) + 24));
            v1031 = (__int64)(*(__int64*)((char*)(v1007)));
            v1032 = (__int64)(v1030 + v1029);
            v1033 = (unsigned int)(*(int*)((char*)(v1032) + 44));
            *(int*)((char*)(v1032) + 40) = (int)((unsigned int)(v1009));
            if ((int)(v1033) >= (int)0) {
                __assume(v1031 != 0);
                v1035 = (__int64)(*(__int64*)((char*)(v1032) + 32));
                v1036 = (unsigned int)(v1033 & (unsigned int)1073741823);
                v1037 = (unsigned int)(v1036 * 4);
                ((vc1*)(v1031))->s4((__int64)(v1035), (int)((int)(v1037)));
            }
            v1028 = (unsigned int)(v1028 + (unsigned int)1);
            *(__int64*)((char*)(v1032) + 32) = (__int64)(v1009);
            *(int*)((char*)(v1032) + 44) = (int)((int)((-2147483647 - 1)));
            v1029 = (__int64)(v1029 + (__int64)48);
        } while ((int)(v1028) < (int)*(int*)((char*)(v1007) + 32));
    }
    v1053 = (unsigned int)(*(int*)((char*)(v1007) + 36));
    v1054 = (__int64)(*(__int64*)((char*)(v1007)));
    *(int*)((char*)(v1007) + 32) = (int)((unsigned int)(v1009));
    if ((int)(v1053) >= (int)0) {
        v1057 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        v1058 = (unsigned int)(v1053 & (unsigned int)1073741823);
        v1056 = (__int64)(((VolAt___int64*)((char*)(v1054)))->v);
        v1059 = (unsigned int)(v1058 * (unsigned int)3);
        v1060 = (unsigned int)(v1059 << (unsigned char)4);
        (*(void(**)(__int64, __int64, int))((char*)(v1056) + 32))(v1054, (__int64)(v1057), (int)((int)(v1060)));
    }
    ((int*)((char*)(v1007) + 36))[0] = (int)((int)((-2147483647 - 1)));
    *(__int64*)((char*)(v1007) + 24) = (__int64)(v1009);
    return;
}
}   // namespace f4m_141a7c870

// @f4 0x141a7c960
// hkMemorySnapshot::~hkMemorySnapshot   hkmemorysnapshot.cpp:71
namespace f4m_141a7c970 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void hkStackTracer_CallTree_dtor(void*);
void hkMemorySnapshot_clear(void*);

void hkMemorySnapshot_dtor(Object* apArg1)
{
    hkMemorySnapshot_clear(apArg1);
    hkStackTracer_CallTree_dtor(&apArg1->m40);
}
}   // namespace f4m_141a7c970

// @f4 0x141a7c990
// hkMemorySnapshot::addProvider   hkmemorysnapshot.cpp:76
namespace f4m_141a7c9a0 {
// Havok 2014.1 hkMemorySnapshot.h, reduced: the call tree member is left out
class hkMemorySnapshot
{
public:
	typedef int ProviderId;

	struct Allocation
	{
		const void* m_start;
		int m_size;
		int m_sourceId;
		int m_traceId;
		int m_status;
	};

	struct Provider
	{
		char m_name[32];
		hkArrayBase<int> m_parentIndices;
	};

	ProviderId addProvider(const char* name, ProviderId parent = -1);

	hkMemoryAllocator* m_mem;
	hkArrayBase<Allocation> m_allocations;
	hkArrayBase<Provider> m_providers;
	ProviderId m_routerWiring[5];
};

// src: PC_PDB_2019 0x141a7c9a0
hkMemorySnapshot::ProviderId hkMemorySnapshot::addProvider(const char* name, ProviderId parent)
{
	ProviderId id = m_providers.getSize();
	Provider& p = m_providers._expandOne(*m_mem);
	hkString::strNcpy(p.m_name, name, sizeof(p.m_name) - 1);
	p.m_name[sizeof(p.m_name) - 1] = 0;
	if (parent != -1)
	{
		p.m_parentIndices._pushBack(*m_mem, parent);
	}
	return id;
}
}   // namespace f4m_141a7c9a0

// @f4 0x141a7ca80
// hkMemorySnapshot::addParentProvider   hkmemorysnapshot.cpp:87
namespace f4m_141a7ca90 {
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkMemorySnapshot_addParentProvider(uint64_t *argument1,int argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)argument2 * 0x30 + argument1[3];
  if (*(uint32_t *)(value1 + 0x28) == (*(uint32_t *)(value1 + 0x2c) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(*argument1), (uint64_t)(value1 + 0x20), (uint64_t)(4));
  }
  *(uint32_t *)(*(int64_t *)(value1 + 0x20) + (int64_t)*(int *)(value1 + 0x28) * 4) = argument3;
  *(int *)(value1 + 0x28) = *(int *)(value1 + 0x28) + 1;
  return;
}
}   // namespace f4m_141a7ca90

// @f4 0x141a7cae0
// hkMemorySnapshot::addItem   hkmemorysnapshot.cpp:93
namespace f4m_141a7caf0 {
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& expandOne(hkMemoryAllocator& mem)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(mem, this, sizeof(T));
        return m_data[m_size++];
    }
};

template <class E, class S>
struct hkEnum
{
    S m_storage;
};

class hkMemorySnapshot
{
public:
    enum StatusBits
    {
        STATUS_USED = 1
    };

    struct Allocation
    {
        const void* m_start;        // 0x00
        int m_size;                 // 0x08
        int m_traceId;              // 0x0c
        int m_parentId;             // 0x10
        signed char m_status;       // 0x14
    };
    struct Provider { char data[0x18]; };

    int addItem(int id, hkEnum<StatusBits, signed char> status, const void* address, int size);

    hkMemoryAllocator* m_mem;                       // 0x00
    hkArrayBase<Allocation> m_allocations;          // 0x08
    hkArrayBase<Provider> m_providers;              // 0x18
};

// src: PC_PDB_2019 0x141a7caf0
int hkMemorySnapshot::addItem(int id, hkEnum<StatusBits, signed char> status, const void* address, int size)
{
    int index = m_allocations.m_size;
    Allocation& a = m_allocations.expandOne(*m_mem);
    a.m_start = address;
    a.m_size = size;
    a.m_traceId = id;
    a.m_parentId = -1;
    a.m_status = status.m_storage;
    return index;
}
}   // namespace f4m_141a7caf0

// @f4 0x141a7cba0
// hkMemorySnapshot::setCallStack   hkmemorysnapshot.cpp:105
namespace f4m_141a7cbb0 {
// src: PC_PDB_2019 0x141a7cbb0
class hkMemoryAllocator;
struct hkStackTracer { class CallTree { public: char pad[0x20]; int insertCallStack(const unsigned long long* addresses, int numAddresses); }; };
class hkMemorySnapshot {
public:
    struct Allocation { unsigned long long start; unsigned long long size; int callStackId; int pad; };
    struct Provider { char pad[0x20]; };
    hkMemoryAllocator* m_mem;
    Allocation* m_allocData; int m_allocSize; int m_allocCap;
    Provider* m_provData; int m_provSize; int m_provCap;
    int m_routerWiring[6];
    hkStackTracer::CallTree m_callTree;
    void setCallStack(int id, const unsigned long long* addresses, int numAddresses);
};
void hkMemorySnapshot::setCallStack(int id, const unsigned long long* addresses, int numAddresses) {
    Allocation* a = &m_allocData[id];
    a->callStackId = m_callTree.insertCallStack(addresses, numAddresses);
}
}   // namespace f4m_141a7cbb0

// @f4 0x141a7cbe0
// hkMemorySnapshot::sort   hkmemorysnapshot.cpp:125
namespace f4m_141a7cbf0 {
struct Container_141a7cbf0
{
    uint64_t unk00;   
    void* items;      
    int32_t count;    
};

extern uint8_t compareAllocations;

void hkAlgorithm_quickSortRecursive(void* items, int index, int count, void* callback);

void hkMemorySnapshot_sort(Container_141a7cbf0* container)
{
    int count = container->count;
    if (count <= 1)
        return;

    hkAlgorithm_quickSortRecursive(container->items, 0, count - 1, &compareAllocations);
}
}   // namespace f4m_141a7cbf0

// @f4 0x141a7cc10
// hkMemorySnapshot::allocationDiff   hkmemorysnapshot.cpp:130
namespace f4m_141a7cc20 {
class hkMemorySnapshot {
public:
    struct Allocation {
        const void* m_start;
        int m_size, m_sourceId, m_traceId;
        hkUint8 m_status;
        bool operator==(const Allocation& rhs) const {
            return m_start == rhs.m_start && m_size == rhs.m_size && m_sourceId == rhs.m_sourceId && m_status == rhs.m_status;
        }
    };
    void* m_allocator;
    hkArray<Allocation> m_allocations;
    static void allocationDiff(const hkMemorySnapshot&, const hkMemorySnapshot&, hkArray<Allocation>&, hkArray<Allocation>&);
};

// src: PC_PDB_2019 0x141a7cc20
void hkMemorySnapshot::allocationDiff(const hkMemorySnapshot& before, const hkMemorySnapshot& after,
                                      hkArray<Allocation>& removed, hkArray<Allocation>& added) {
    removed.clear();
    added.clear();
    const Allocation* a = before.m_allocations.begin();
    const Allocation* b = after.m_allocations.begin();
    const Allocation* aEnd = before.m_allocations.end();
    const Allocation* bEnd = after.m_allocations.end();
    while (a < aEnd && b < bEnd) {
        if (*a == *b) {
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
    while (a < aEnd) removed.pushBack(*a++);
    while (b < bEnd) added.pushBack(*b++);
}
}   // namespace f4m_141a7cc20

// @f4 0x141a7cef0
// hkMemorySnapshot::dumpAllocation   hkmemorysnapshot.cpp:185
namespace f4m_141a7cf00 {
// hkMemorySnapshot::dumpAllocation
// src: PC_PDB_2019 0x141a7cf00

extern const char DAT_142c55330[];

class hkStackTracer {
public:
    class CallTree {
    public:
        void dumpTrace(int id, hkOstream& stream) const;
    };
};

class hkMemorySnapshot {
public:
    enum StatusBits { STATUS_OVERHEAD, STATUS_USED, STATUS_UNUSED };

    struct Allocation {
        const void* m_start;   // 00
        int m_size;            // 08
        int m_sourceId;        // 0c
        int m_traceId;         // 10
        hkUint8 m_status;      // 14
    };

    void dumpAllocation(const Allocation& a, hkOstream& stream) const;

    char m_pad00[0x40];                // 00
    hkStackTracer::CallTree m_callTree;  // 40
};

void hkMemorySnapshot::dumpAllocation(const Allocation& a, hkOstream& stream) const
{
    stream << "Alloc: ";
    stream << a.m_start << " Size: " << a.m_size << DAT_142c55330;
    stream << a.m_start << " Provider: " << a.m_sourceId << DAT_142c55330;
    const char* status;
    if (a.m_status == STATUS_OVERHEAD) {
        status = "overhead";
    } else if (a.m_status == STATUS_USED) {
        status = "used";
    } else {
        status = "unused";
    }
    stream << a.m_start << " Status: " << status << DAT_142c55330;
    m_callTree.dumpTrace(a.m_traceId, stream);
}
}   // namespace f4m_141a7cf00

// @f4 0x141a7d010
// _compareAllocations   hkmemorysnapshot.cpp:119
namespace f4m_141a7d020 {
struct Entry_141a7d020 { uint64_t key; int priority; };

int compareAllocations_2(const Entry_141a7d020* left, const Entry_141a7d020* right)
{
    return left->key < right->key || (left->key == right->key && left->priority > right->priority);
}
}   // namespace f4m_141a7d020

// @f4 0x141a7d140
// hkAlgorithm::quickSortRecursive<hkMemorySnapshot::Allocation,unsigned int (__cdecl*)(hkMemorySnapshot::Allocation const &,hkMemorySnapshot::Allocation const &)>   hksort.inl:92
namespace f4m_141a7d150 {
// src: PDB 1.10.155

struct Alloc_141a7d150 { uint64_t a; uint64_t b; uint64_t c; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive_141a7d150(
    Alloc_141a7d150* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Alloc_141a7d150&, const Alloc_141a7d150&))
{
    int i, j;
    __declspec(align(16)) Alloc_141a7d150 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Alloc_141a7d150& a = pArr[i];
                Alloc_141a7d150& b = pArr[j];
                __declspec(align(16)) Alloc_141a7d150 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141a7d150(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141a7d150

// @f4 0x141a7d3f0
// hkMemorySnapshot::Provider::operator delete   hkmemorysnapshot.h:120
namespace f4m_141a7d400 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkMemorySnapshot_Provider_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a7d400

// @f4 0x141a7d4b0
// hkMemorySnapshot::Provider::`scalar deleting destructor'
namespace f4m_141a7d4c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkMemorySnapshot_Provider_scalar_deleting_destructor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_141a7d4c0

// @f4 0x141a7d4f0
// hkArrayBase<hkMemorySnapshot::Allocation>::_append   hkarray.inl:406
namespace f4m_141a7d500 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkMemorySnapshot { struct Allocation { uint64_t a[3]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_141a7d500(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkMemorySnapshot::Allocation>::_append_141a7d500(hkMemoryAllocator& alloc, const hkMemorySnapshot::Allocation* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkMemorySnapshot::Allocation* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkMemorySnapshot::Allocation(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_141a7d500

// @f4 0x141a7d5a0
// hkArrayBase<hkMemorySnapshot::Allocation>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a7d5b0 {
// src: PC_PDB_2019 0x141a7d5b0

struct hkMemoryAllocator_141a7d5b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a7d5b0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141a7d5b0(hkArrayBase_141a7d5b0* self, hkMemoryAllocator_141a7d5b0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141a7d5b0

// @f4 0x141a7d5f0
// hkArrayBase<hkMemorySnapshot::Provider>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a7d600 {
// src: PC_PDB_2019 0x141a7d600

struct hkMemoryAllocator_141a7d600 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a7d600 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141a7d600(hkArrayBase_141a7d600* self, hkMemoryAllocator_141a7d600* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141a7d600

// @f4 0x141a7d640
// hkArrayBase<hkMemorySnapshot::Allocation>::_expandOne   hkarray.inl:361
namespace f4m_141a7d650 {
// src: PC_PDB_2019 0x141a7d650
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkMemorySnapshot
{
	struct Allocation
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a7d650
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkMemorySnapshot::Allocation>;
}   // namespace f4m_141a7d650

// @f4 0x141a7d690
// hkArrayBase<hkMemorySnapshot::Provider>::_expandOne   hkarray.inl:361
namespace f4m_141a7d6a0 {
struct EntryArray_141a7d8b0;

struct Object_141a7d6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

struct EntryArray_141a7d6a0
{
    Object_141a7d6a0* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,EntryArray_141a7d8b0*,int32_t);

Object_141a7d6a0* hkArrayBase_expandOne(EntryArray_141a7d6a0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (EntryArray_141a7d8b0*)array, 0x30);

    Object_141a7d6a0* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk2c = 0x80000000;
        entry->unk20 = 0;
        entry->unk28 = 0;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141a7d6a0

// @f4 0x141a7d700
// hkArrayBase<hkMemorySnapshot::Allocation>::_pushBack   hkarray.inl:274
namespace f4m_141a7d710 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

void* hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141a7d710

// @f4 0x141a7d770
// hkArrayBase<hkMemorySnapshot::Allocation>::_reserve   hkarray.inl:76
namespace f4m_141a7d780 {
struct HashSlot_141a770d0;
struct HashTable_141a770d0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141a770d0*,void*,HashTable_141a770d0*,int,int);

HashSlot* hkArrayBase_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141a770d0*)slot, key, (HashTable_141a770d0*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a7d780

// @f4 0x141a7d8a0
// hkArray<hkMemorySnapshot::Allocation,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a7d8b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// the container heap allocator instance
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

class hkMemorySnapshot
{
public:
    struct Allocation
    {
        const void* m_start;
        int m_size;
        int m_sourceId;
        int m_traceId;
        signed char m_status;
    };
};

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x141a7d8b0
template <>
void hkArray<hkMemorySnapshot::Allocation, hkContainerHeapAllocator>::pushBack(const hkMemorySnapshot::Allocation& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkMemorySnapshot::Allocation));
    }
    if (&m_data[m_size] != 0)
    {
        hkMemorySnapshot::Allocation* slot = &m_data[m_size];
        *slot = e;
    }
    ++m_size;
}
}   // namespace f4m_141a7d8b0
