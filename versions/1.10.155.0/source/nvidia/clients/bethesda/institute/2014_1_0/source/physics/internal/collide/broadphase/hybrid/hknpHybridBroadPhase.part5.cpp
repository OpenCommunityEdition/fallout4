#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141798690
// `anonymous namespace'::ClosestPointVisitor::ClosestPointVisitor   hknphybridbroadphaseutils.cxx:2088
namespace f4m_1417986a0 {
extern __declspec(align(16)) unsigned char DAT_142c5b760[];
void hknpInplaceTriangleShape_ctor(void*, float) throw();

struct TwoVec
{
    __m128 a;
    __m128 b;
};

struct ClosestPointVisitor
{
    ClosestPointVisitor* ClosestPointVisitor_ctor(void* query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, void* bodies, const void* intSpaceUtil, void* collector);
};

ClosestPointVisitor* ClosestPointVisitor::ClosestPointVisitor_ctor(void* query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, void* bodies, const void* intSpaceUtil, void* collector)
{
    __int64 shapeA = (__int64)this + 64;
    __int64 self = (__int64)this;
    posInWorldSpace.store<4, HK_IO_BYTE_ALIGNED>((float*)((char*)this + 16));
    halfExtentInWorldSpace.store<4, HK_IO_BYTE_ALIGNED>((float*)((char*)this + 32));
    hknpInplaceTriangleShape_ctor((void*)shapeA, 0.0f);
    __int64 shapeB = self + 304;
    hknpInplaceTriangleShape_ctor((void*)shapeB, 0.0f);
    *(__int64*)((char*)(self) + 568) = shapeB;
    TwoVec tv;
    tv.a = *(__m128*)DAT_142c5b760;
    tv.b = _mm_setzero_ps();
    *(__int64*)((char*)(self) + 560) = shapeA;
    *(int*)((char*)(self) + 576) = 1;
    __int64 zero = (unsigned int)0;
    *(__int64*)((char*)(self) + 544) = zero;
    *(__int64*)((char*)(self) + 552) = zero;
    *(__int64*)((char*)(self) + 592) = (__int64)bodies;
    *(__int64*)((char*)(self) + 584) = (__int64)query;
    *(__int64*)((char*)(self) + 600) = (__int64)collector;
    *(int*)((char*)(self) + 632) = -1;
    *(int*)((char*)(self) + 636) = (int)(unsigned int)zero;
    {
        __int64& selfRef = self;
        __int64& zeroRef = zero;
        *(__int64*)((char*)(selfRef) + 608) = zeroRef;
        *(__int64*)((char*)(selfRef) + 616) = zeroRef;
    }
    *(TwoVec*)((char*)(self) + 672) = tv;
    *(__int64*)((char*)(self) + 624) = zero;
    *(__int64*)((char*)(self) + 640) = zero;
    *(__int64*)((char*)(self) + 648) = zero;
    *(__int64*)((char*)(self) + 660) = zero;
    *(int*)((char*)(self) + 656) = (int)(unsigned int)zero;
    *(__int64*)((char*)(self) + 704) = (__int64)intSpaceUtil;
    return this;
}
}   // namespace f4m_1417986a0

// @f4 0x1417987a0
// `anonymous namespace'::PointQueryVisitor::PointQueryVisitor   hknphybridbroadphaseutils.cxx:1977
namespace f4m_1417987b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xef];
    unsigned char m100; // +0x100
    char pad101[0xef];
    void* m1f0; // +0x1f0
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    void* m208; // +0x208
    int m210; // +0x210
    uint8_t pad214[0x4];
    void* m218; // +0x218
    void* m220; // +0x220
    void* m228; // +0x228
    void* m230; // +0x230
};

void hknpInplaceTriangleShape_ctor(void*, float) throw();
Object* PointQueryVisitor_ctor(Object* __restrict apArg1, void* apArg2, void* apArg3, void* apArg4, void* __restrict apArg5)
{
    hknpInplaceTriangleShape_ctor(&apArg1->m10, 0.0f);
    hknpInplaceTriangleShape_ctor(&apArg1->m100, 0.0f);
    apArg1->m208 = &apArg1->m100;
    apArg1->m200 = &apArg1->m10;
    (&apArg1->m210)[0] = 1;
    apArg1->m1f0 = 0;
    (&apArg1->m1f8)[0] = 0;
    (&apArg1->m218)[0] = apArg2;
    (&apArg1->m220)[0] = apArg3;
    apArg1->m228 = apArg5;
    apArg1->m230 = apArg4;
    return apArg1;
}
}   // namespace f4m_1417987b0

// @f4 0x141798850
// `anonymous namespace'::RayCastVisitor::RayCastVisitor   hknphybridbroadphaseutils.cxx:37
namespace f4m_141798860 {
// src: PC_PDB_2019 0x141798860 (declaration types; members are read and written at byte offsets)

void hknpInplaceTriangleShape_ctor(uint8_t*, float);

uint64_t RayCastVisitor_ctor(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    __m128 t0;
    hknpInplaceTriangleShape_ctor((a0 + 0x40), 0.0f);
    *(uint64_t*)(a0 + 0x148) = (uint64_t)(a0 + 0x40);
    *(uint32_t*)(a0 + 0x150) = 1;
    *(uint64_t*)(a0 + 0x130) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x138) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x140) = (uint64_t)0;
    _mm_storeu_ps((float*)(a0 + 0x160), *(__m128*)((uint8_t*)(uint8_t*)a1));
    _mm_storeu_ps((float*)(a0 + 0x170), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x10));
    _mm_storeu_ps((float*)(a0 + 0x180), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x20));
    _mm_storeu_ps((float*)(a0 + 0x190), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x30));
    _mm_storeu_ps((float*)(a0 + 0x1a0), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x40));
    t0 = *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x50);
    *(uint64_t*)(a0 + 0x1c0) = a2;
    _mm_storeu_ps((float*)(a0 + 0x1b0), t0);
    *(uint64_t*)(a0 + 0x1c8) = a3;
    *(uint64_t*)(a0 + 0x1d0) = a4;
    return (uint64_t)a0;
}
}   // namespace f4m_141798860

// @f4 0x141798ab0
// UpdateHelper::UpdateHelper   hknphybridbroadphaseutils.cxx:289
namespace f4m_141798ac0 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;

extern uint32_t hkContainerTempAllocator_s_alloc;
extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

struct Entry16_141798ac0
{
    uint64_t unk00;                     
    uint64_t unk08;                     
};

struct Item_141798ac0
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    int32_t index;                      
};

struct ItemList_141798ac0
{
    Item_141798ac0** items;             
    int32_t count;                      
};

struct Array32_141798ac0
{
    uint32_t* data;                     
    int32_t count;                      
    uint32_t flags;                     
    uint32_t storage[128];              
};

struct Array8_141798ac0
{
    uint8_t* data;                      
    int32_t count;                      
    uint32_t flags;                     
    uint8_t storage[1024];              
};

struct Array16_141798ac0
{
    Entry16_141798ac0* data;            
    int32_t count;                      
    uint32_t flags;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    Entry16_141798ac0 storage[64];      
};

struct BufferObject_141798ac0
{
    Array32_141798ac0 words;            
    Array8_141798ac0 bytes;             
    Array16_141798ac0 entries;          
};

static inline int32_t ExpandedCapacity_141798ac0(int32_t capacity, int32_t requested)
{
    int32_t doubled = capacity * 2;
    return requested < doubled ? doubled : requested;
}

BufferObject_141798ac0* UpdateHelper_ctor(BufferObject_141798ac0* object, int32_t byteCount, int32_t itemCount, ItemList_141798ac0* list)
{
    object->words.flags = 0x80000080;
    Array8_141798ac0* bytes = &object->bytes;
    Array16_141798ac0* entries = &object->entries;
    object->words.data = object->words.storage;
    object->words.count = 0;
    bytes->count = 0;
    bytes->flags = 0x80000400;
    bytes->data = bytes->storage;
    entries->count = 0;
    entries->data = entries->storage;
    entries->flags = 0x80000040;

    char context;
    int32_t capacity = (int32_t)(object->words.flags & 0x3fffffff);
    if (capacity < itemCount)
        hkArrayUtil_reserve((HashSlot_14179a7c0*)&context, reinterpret_cast<uint8_t*>(&hkContainerTempAllocator_s_alloc), (HashTable_14179a7c0*)object, ExpandedCapacity_141798ac0(capacity, itemCount), 4);
    object->words.count = itemCount;

    capacity = (int32_t)(entries->flags & 0x3fffffff);
    if (capacity < byteCount)
        hkArrayUtil_reserve((HashSlot_14179a7c0*)&context, &hkContainerHeapAllocator_s_alloc, (HashTable_14179a7c0*)entries, ExpandedCapacity_141798ac0(capacity, byteCount), 0x10);
    entries->count = byteCount;

    capacity = (int32_t)(bytes->flags & 0x3fffffff);
    if (capacity < byteCount)
        hkArrayUtil_reserve((HashSlot_14179a7c0*)&context, reinterpret_cast<uint8_t*>(&hkContainerTempAllocator_s_alloc), (HashTable_14179a7c0*)bytes, ExpandedCapacity_141798ac0(capacity, byteCount), 1);
    bytes->count = byteCount;

    for (int32_t i = 0; i < list->count; ++i)
        object->words.data[list->items[i]->index] = i;

    for (int64_t i = 0; i < byteCount; ++i)
        bytes->data[i] = 0;

    return object;
}
}   // namespace f4m_141798ac0

// @f4 0x141798c60
// `anonymous namespace'::DirtyBodyDispatcher<256>::~DirtyBodyDispatcher<256>   hknphybridbroadphase.cpp:201
namespace f4m_141798c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    uint8_t pad20[0x400];
    unsigned char m420; // +0x420
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hknpHybridBroadPhaseInternals_assignBodiesToTrees(void*, void*, void*, int, void*);

void DirtyBodyDispatcher_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        hknpHybridBroadPhaseInternals_assignBodiesToTrees(apArg1->m0, apArg1->m10, &apArg1->m420, apArg1->m18, apArg1->m8);
        apArg1->m18 = 0;
    }
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace f4m_141798c70
