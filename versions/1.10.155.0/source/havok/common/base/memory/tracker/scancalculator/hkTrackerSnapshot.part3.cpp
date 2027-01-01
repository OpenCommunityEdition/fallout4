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
