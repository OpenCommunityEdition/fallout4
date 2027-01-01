#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141abba00
// hkTrackerSnapshot::checkConsistent   hktrackersnapshot.cpp:241
namespace f4m_141abba10 {
typedef unsigned __int64 hk_size_t;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
	hkResult(hkResultEnum e) : m_enum(e) {}
	hkResult(const hkResult& o) : m_enum(o.m_enum) {}
	hkResultEnum m_enum;
};

template <typename T>
struct hkArrayBase
{
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkMemoryAllocator;

struct hkMemorySnapshot
{
	struct Allocation
	{
		const void* m_start;
		int m_size;
		int m_sourceId;
		int m_status;
	};
	hkMemoryAllocator* m_mem;
	hkArrayBase<Allocation> m_allocations;
	char m_pad[0x60 - 0x18];
};

struct hkDefaultMemoryTracker
{
	struct ClassAlloc
	{
		enum { FLAG_REFERENCED_OBJECT = 1, FLAG_EXTERNAL = 2 };
		const char* m_typeName;
		hk_size_t m_size;
		void* m_ptr;
		int m_flags;
	};
};

class hkTrackerSnapshot
{
public:
	hkResult checkConsistent() const;

	hkMemoryAllocator* m_mem;
	hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
	hkMemorySnapshot m_rawSnapshot;
	hkArrayBase<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141abba10
hkResult hkTrackerSnapshot::checkConsistent() const
{
	const hkArrayBase<hkMemorySnapshot::Allocation>& allocs = m_rawSnapshot.m_allocations;

	for (int i = 0; i < allocs.getSize() - 1; i++)
	{
		if (allocs[i].m_start > allocs[i + 1].m_start)
		{
			return HK_FAILURE;
		}
	}

	const int numClassAllocs = m_classAllocations.getSize();
	for (int i = 0; i < numClassAllocs; i++)
	{
		const hkDefaultMemoryTracker::ClassAlloc& classAlloc = m_classAllocations[i];
		if (classAlloc.m_flags & hkDefaultMemoryTracker::ClassAlloc::FLAG_EXTERNAL)
		{
			continue;
		}

		int j = 0;
		for (; j < allocs.getSize(); j++)
		{
			const hkMemorySnapshot::Allocation& alloc = allocs[j];
			const char* start = (const char*)alloc.m_start;
			const char* end = start + alloc.m_size;
			const char* ptr = (const char*)classAlloc.m_ptr;
			if (ptr < start)
			{
				return HK_FAILURE;
			}
			if (ptr < end)
			{
				if (ptr + classAlloc.m_size > end)
				{
					return HK_FAILURE;
				}
				break;
			}
		}
		if (j >= allocs.getSize())
		{
			return HK_FAILURE;
		}
	}
	return HK_SUCCESS;
}
}   // namespace f4m_141abba10

// @f4 0x141abbb70
// hkTrackerSnapshot::findAllocationForClassAllocation   hktrackersnapshot.cpp:344
namespace f4m_141abbb80 {
// src: PC_PDB_2019 0x141abbb80

namespace hkMemorySnapshot {
struct Allocation {
    const void* m_start;
    int m_size;
    int m_sourceId;
    int m_traceId;
    signed char m_status;
};
}

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    const char* m_typeName;
    unsigned __int64 m_size;
    void* m_ptr;
    int m_flags;
};
}

struct hkTrackerSnapshot {
    char m_pad00[0x20];
    hkMemorySnapshot::Allocation* m_allocations;
    int m_numAllocations;
    char m_pad2c[0x68];

    hkMemorySnapshot::Allocation const* findAllocationForClassAllocation(
        hkDefaultMemoryTracker::ClassAlloc const& classAlloc);
};

// src: PC_PDB_2019 0x141abbb80
hkMemorySnapshot::Allocation const* hkTrackerSnapshot::findAllocationForClassAllocation(
    hkDefaultMemoryTracker::ClassAlloc const& classAlloc)
{
    hkMemorySnapshot::Allocation* base = m_allocations;
    int num = m_numAllocations;

    for (;;) {
        if (num <= 0) return 0;
        const char* ws = (const char*)classAlloc.m_ptr;
        const char* we = ws + classAlloc.m_size;
        int half = num / 2;
        hkMemorySnapshot::Allocation* a = base + half;
        const char* as = (const char*)a->m_start;

        if (we < as) {
            num = half;
        } else if (ws >= as + a->m_size) {
            num = num + (-1 - half);
            base = base + (half + 1);
        } else {
            if (ws < as || we > as + a->m_size) return 0;
            return a;
        }
    }
}
}   // namespace f4m_141abbb80

// @f4 0x141abbc60
// hkTrackerSnapshot::hkTrackerSnapshot   hktrackersnapshot.cpp:42
namespace f4m_141abbc70 {
extern uint8_t s_malloc_f[];
extern void hkMemorySnapshot_ctor(uint64_t, uint64_t);

uint64_t * hkTrackerSnapshot_ctor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(s_malloc_f);
  argument1[1] = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x14) = 0x80000000;
  hkMemorySnapshot_ctor((uint64_t)(argument1 + 3), (uint64_t)(0));
  argument1[0xf] = 0;
  *(uint32_t *)(argument1 + 0x10) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x84) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141abbc70

// @f4 0x141abbcc0
// hkTrackerSnapshot::hkTrackerSnapshot   hktrackersnapshot.cpp:47
namespace f4m_141abbcd0 {
// src: PC_PDB_2019 0x141abbcd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkMemoryAllocator;

struct hkArrayBase_hkDefaultMemoryTracker_ClassAlloc
{
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMemorySnapshot
{
public:
    hkMemorySnapshot(hkMemoryAllocator*);
    ~hkMemorySnapshot();

    uint8_t data[0x60];
};

struct hkArrayBase_char
{
    hkArrayBase_char() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkTrackerSnapshot
{
public:
    hkTrackerSnapshot(hkMemoryAllocator*);

    hkMemoryAllocator* m_mem;   // 00
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc m_classAllocations;   // 08 hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>
    hkMemorySnapshot m_rawSnapshot;   // 18
    hkArrayBase_char m_memSysStatistics;   // 78 hkArrayBase<char>
};

hkTrackerSnapshot::hkTrackerSnapshot(hkMemoryAllocator* mem)
    : m_mem(mem), m_classAllocations(), m_rawSnapshot(0), m_memSysStatistics()
{
}
}   // namespace f4m_141abbcd0

// @f4 0x141abbd20
// hkTrackerSnapshot::hkTrackerSnapshot   hktrackersnapshot.cpp:53
namespace f4m_141abbd30 {
class hkMemoryAllocator {};

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    uint64_t m_data;
};
}

template <class T>
struct hkArrayBase {
    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* items, int count);

    T* m_data;
    int m_size;
    int m_capacity;
};

class hkMemorySnapshot {
public:
    hkMemorySnapshot(const hkMemorySnapshot& rhs);
    char m_storage[96];
};

class hkTrackerSnapshot {
public:
    hkMemoryAllocator* m_mem;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
    hkMemorySnapshot m_rawSnapshot;
    hkArrayBase<char> m_memSysStatistics;

    hkTrackerSnapshot(const hkTrackerSnapshot& rhs);
};

// src: PC_PDB_2019 0x141abbd30
hkTrackerSnapshot::hkTrackerSnapshot(const hkTrackerSnapshot& rhs)
    : m_mem(rhs.m_mem)
    , m_classAllocations()
    , m_rawSnapshot(rhs.m_rawSnapshot)
    , m_memSysStatistics()
{
    m_classAllocations._append(*m_mem, rhs.m_classAllocations.m_data, rhs.m_classAllocations.m_size);
}
}   // namespace f4m_141abbd30

// @f4 0x141abbdb0
// hkTrackerSnapshot::~hkTrackerSnapshot   hktrackersnapshot.cpp:58
namespace f4m_141abbdc0 {
class Allocator_141abbdc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

void hkMemorySnapshot_dtor(void* nested);

struct Nested_141abbdc0 {
    uint8_t unk00[0x60];              
};

struct DualBuffer_141abbdc0 {
    Allocator_141abbdc0* allocator;   
    void* data1;                      
    uint32_t unk10;                   
    int32_t count1;                   
    Nested_141abbdc0 nested;          
    void* data2;                      
    uint32_t unk80;                   
    int32_t count2;                   
};

void hkTrackerSnapshot_dtor(DualBuffer_141abbdc0* object)
{
    Allocator_141abbdc0* allocator = object->allocator;
    int32_t count1 = object->count1;
    object->unk10 = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        allocator->unk20(object->data1, bytes1);
    }
    object->data1 = 0;
    (&object->count1)[0] = static_cast<int32_t>(0x80000000u);
    int32_t count2 = object->count2;
    allocator = object->allocator;
    object->unk80 = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff);
        allocator->unk20(object->data2, bytes2);
    }
    object->data2 = 0;
    object->count2 = static_cast<int32_t>(0x80000000u);
    hkMemorySnapshot_dtor(&object->nested);
}
}   // namespace f4m_141abbdc0

// @f4 0x141abbe40
// _compareClassAllocs   hktrackersnapshot.cpp:26
namespace f4m_141abbe50 {
struct Record_141abbe50 { unsigned char unknown[16]; uint64_t key; };

int compareClassAllocs(const Record_141abbe50* left, const Record_141abbe50* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141abbe50

// @f4 0x141abbe60
// arrayBaseSwap<hkDefaultMemoryTracker::ClassAlloc>   hktrackersnapshot.cpp:32
namespace f4m_141abbe70 {
struct SwapItem_141abbe70
{
    void* unk00;      
    uint32_t unk08;   
    uint32_t unk0c;   
};

void arrayBaseSwap_f(SwapItem_141abbe70* a, SwapItem_141abbe70* b)
{
    void* aPtr = a->unk00;
    uint32_t aField8 = a->unk08;
    uint32_t aFieldC = a->unk0c;

    uint32_t bFieldC = b->unk0c;
    uint32_t bField8 = b->unk08;
    void* bPtr = b->unk00;

    a->unk00 = bPtr;
    a->unk08 = bField8;
    a->unk0c = bFieldC;

    b->unk00 = aPtr;
    b->unk08 = aField8;
    b->unk0c = aFieldC;
}
}   // namespace f4m_141abbe70

// @f4 0x141abbf40
// hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc,unsigned int (__cdecl*)(hkDefaultMemoryTracker::ClassAlloc const &,hkDefaultMemoryTracker::ClassAlloc const &)>   hksort.inl:92
namespace f4m_141abbf50 {
// src: PC_PDB_2019 0x141abbf50

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

class hkDefaultMemoryTracker { public: struct ClassAlloc { const char* m_typeName; uint64_t m_size; void* m_ptr; int m_flags; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef unsigned int (*CmpFn_t)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&);
template <>
void hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, CmpFn_t>(hkDefaultMemoryTracker::ClassAlloc* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkDefaultMemoryTracker::ClassAlloc* pi = pArr + i;
                hkDefaultMemoryTracker::ClassAlloc* pj = pArr + j;
                __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141abbf50

// @f4 0x141abc200
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_append   hkarray.inl:406
namespace f4m_141abc210 {
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_append  // src: PC_PDB_2019 0x141abc210
// The element type and the array header as the game lays them out.  // src: PDB 1.10.155
struct hkClassAlloc
{
	const char* m_typeName;
	unsigned __int64 m_size;
	void* m_ptr;
	int m_flags;
};

struct hkArrayBaseClassAlloc
{
	hkClassAlloc* m_data;
	int m_size;
	int m_capacityAndFlags;

	void hkArrayBase_append(void* alloc, const hkClassAlloc* a, int numtoinsert);
};

typedef int hkResult;

// hkArrayUtil::_reserve  // src: PDB 1.10.155
extern "C" void hkArrayUtil_reserve(hkResult* result, void* alloc, void** data, int capacity, int itemSize);

void hkArrayBaseClassAlloc::hkArrayBase_append(void* alloc, const hkClassAlloc* a, int numtoinsert)
{
	const int newSize = m_size + numtoinsert;
	const int capacity = m_capacityAndFlags & 0x3FFFFFFF;
	if (newSize > capacity)
	{
		std::atomic_signal_fence(std::memory_order_seq_cst);
		if (capacity < newSize)
		{
			int newCapacity = newSize;
			const int doubled = capacity * 2;
			if (newSize < doubled)
				newCapacity = doubled;
			hkResult result;
			hkArrayUtil_reserve(&result, alloc, (void**)&m_data, newCapacity, 32);
		}
	}
	hkClassAlloc* dest = m_data + m_size;
	const __int64 count = numtoinsert;
	std::atomic_signal_fence(std::memory_order_seq_cst);
	for (__int64 i = 0; i < count; ++i)
	{
		hkClassAlloc* current = dest + i;
		if (current)
			*current = a[i];
	}
	m_size = newSize;
}
}   // namespace f4m_141abc210

// @f4 0x141abc2c0
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141abc2d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141abc2d0)

struct hkMemoryAllocator_141abc2d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141abc2d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141abc2d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141abc2d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141abc2d0<Elem_141abc2d0>;
}   // namespace f4m_141abc2d0

// @f4 0x141abc320
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_expandOne   hkarray.inl:361
namespace f4m_141abc330 {
struct Entry_141abc330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141abc330
{
    Entry_141abc330* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray_141abc330* array, uint32_t itemSize);

Entry_141abc330* hkArrayBase_expandOne(EntryArray_141abc330* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141abc330

// @f4 0x141abc370
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_reserve   hkarray.inl:76
namespace f4m_141abc380 {
struct HashSlot_141ab6830;
struct HashTable_141ab6830;

struct HashSlot_141abc380
{
    uint32_t value;
};

struct HashTable_141abc380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ab6830*,void*,HashTable_141ab6830*,int,int);

HashSlot_141abc380* hkArrayBase_reserve(HashTable_141abc380* table, HashSlot_141abc380* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ab6830*)slot, key, (HashTable_141ab6830*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141abc380

// @f4 0x141abc3d0
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_setSize   hkarray.inl:310
namespace f4m_141abc3e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141abc3e0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abc3e0
template <>
void hkArrayBase<Elem_141abc3e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141abc3e0)));
    }
    m_size = n;
}
}   // namespace f4m_141abc3e0

// @f4 0x142aeaec0
// `dynamic initializer for 's_malloc''   hktrackersnapshot.cpp:23
namespace f4m_142aeaed0 {
void destroy_s_malloc();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_malloc()
{
    atexit_f(destroy_s_malloc);
}
}   // namespace f4m_142aeaed0

// @f4 0x142bfcb20
// `dynamic atexit destructor for 's_malloc''
namespace f4m_142bfcb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_malloc_f;
void hkMemoryAllocator_dtor(void *object);

void destroy_s_malloc() { hkMemoryAllocator_dtor(&s_malloc_f); }
}   // namespace f4m_142bfcb30
