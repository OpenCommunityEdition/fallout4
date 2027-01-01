#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1740
// hkDeepCopier::freeDeepCopy   hkdeepcopier.cpp:200
namespace f4m_1418e1750 {
// hkMemoryRouter::getEasyAllocSize (not bound in the symbol map)
hk_size_t hkMemoryRouter_getEasyAllocSize(hkMemoryAllocator& b, const void* ptr);

// Havok 2014.1 hkTypeInfo.h
class hkTypeInfo
{
	public:
		void cleanupLoadedObject(void* ptr) const;
};

// Havok 2014.1 hkDeepCopier.h
namespace hkDeepCopier
{
	// One record per copied object that needs cleanup, stored at the end of the copy block before the record count.
	struct CleanupRecord
	{
		const hkTypeInfo* m_typeInfo;
		void* m_object;
	};

	hkResult freeDeepCopy(void* data);
}

// src: PC_PDB_2019 0x1418e1750
hkResult hkDeepCopier::freeDeepCopy(void* data)
{
	hk_size_t size = hkMemoryRouter_getEasyAllocSize(hkMemoryRouter::getInstance().heap(), data);
	int numRecords = *(int*)((char*)data + size - sizeof(int));
	if (numRecords)
	{
		CleanupRecord* records = (CleanupRecord*)((char*)data + size - (numRecords * int(sizeof(CleanupRecord)) + int(sizeof(int))));
		for (int i = 0; i < numRecords; ++i)
		{
			if (records[i].m_typeInfo)
			{
				records[i].m_typeInfo->cleanupLoadedObject(records[i].m_object);
			}
		}
	}
	hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), data);
	return HK_SUCCESS;
}
}   // namespace f4m_1418e1750

// @f4 0x1418e18e0
// hkArray<`anonymous namespace'::Copy,hkContainerHeapAllocator>::~hkArray<`anonymous namespace'::Copy,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418e18f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418e18f0)

struct hkMemoryAllocator_1418e18f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418e18f0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418e18f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418e18f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e18f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e18f0<Elem_1418e18f0>;
}   // namespace f4m_1418e18f0

// @f4 0x1418e1950
// hkPointerMap<void *,int,hkContainerHeapAllocator>::~hkPointerMap<void *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1418e1960 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1418e1960

// @f4 0x1418e1990
// hkArrayBase<`anonymous namespace'::Copy>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418e19a0 {
// src: PC_PDB_2019 0x1418e19a0

struct hkMemoryAllocator_1418e19a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1418e19a0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1418e19a0(hkArrayBase_1418e19a0* self, hkMemoryAllocator_1418e19a0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1418e19a0

// @f4 0x1418e19e0
// hkArrayBase<`anonymous namespace'::Copy>::_pushBack   hkarray.inl:274
namespace f4m_1418e19f0 {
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

void hkArrayUtil_reserveMore(void*, Object*, int);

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
}   // namespace f4m_1418e19f0

// @f4 0x1418e1a60
// hkArray<`anonymous namespace'::Copy,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418e1a70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418e1a70)

struct hkMemoryAllocator_1418e1a70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418e1a70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418e1a70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418e1a70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e1a70*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e1a70<Elem_1418e1a70>;
}   // namespace f4m_1418e1a70

// @f4 0x1418e1b20
// hkArray<`anonymous namespace'::Copy,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418e1b30 {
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

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg2->m0;
        sub->m8 = apArg2->m8;
        sub->m10 = apArg2->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1418e1b30
