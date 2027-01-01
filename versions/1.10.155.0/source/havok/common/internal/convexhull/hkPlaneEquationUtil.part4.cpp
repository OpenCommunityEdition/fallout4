#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <windows.h>

// @f4 0x141893280
// hkArray<hkPlaneEquationUtil::IntersectionPoint,hkContainerHeapAllocator>::~hkArray<hkPlaneEquationUtil::IntersectionPoint,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141893290 {
// src: PC_PDB_2019 0x140060630 (twin 0x141893290)

struct hkMemoryAllocator_141893290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141893290 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141893290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141893290*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141893290<Elem_141893290>;
}   // namespace f4m_141893290

// @f4 0x1418932e0
// hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair,hkContainerHeapAllocator>::~hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418932f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418932f0)

struct hkMemoryAllocator_1418932f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418932f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418932f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418932f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418932f0<Elem_1418932f0>;
}   // namespace f4m_1418932f0

// @f4 0x141893360
// hkInplaceArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair,32,hkContainerHeapAllocator>::~hkInplaceArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141893370 {
// src: PC_PDB_2019 0x140060630 (twin 0x141893370)

struct hkMemoryAllocator_141893370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141893370 {
    uint64_t f;
};

template <typename T>
struct hkArray_141893370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141893370*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141893370<Elem_141893370>;
}   // namespace f4m_141893370

// @f4 0x141893440
// hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141893450 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141893450)

struct hkMemoryAllocator_141893450 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141893450 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141893450 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141893450& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141893450<Elem_141893450>;
}   // namespace f4m_141893450

// @f4 0x1418934a0
// hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418934b0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418934b0

// @f4 0x141893500
// hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::_pushBack   hkarray.inl:274
namespace f4m_141893510 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_pushBack(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893510

// @f4 0x141893560
// hkArrayBase<hkPlaneEquationUtil::VisitedEdge>::_pushBack   hkarray.inl:274
namespace f4m_141893570 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_pushBack_2(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893570

// @f4 0x1418935c0
// hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_pushBack   hkarray.inl:274
namespace f4m_1418935d0 {
struct PtrArray_1418935d0 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};

void hkArrayUtil_reserveMore(void* lock, PtrArray_1418935d0* array, int32_t itemSize);

void hkArrayBase_pushBack_3(PtrArray_1418935d0* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1418935d0

// @f4 0x141893640
// hkArray<hkPlaneEquationUtil::IntersectionPoint,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141893650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141893650)

struct hkMemoryAllocator_141893650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141893650 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141893650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141893650*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141893650<Elem_141893650>;
}   // namespace f4m_141893650

// @f4 0x1418936a0
// hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418936b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418936b0)

struct hkMemoryAllocator_1418936b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418936b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418936b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418936b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418936b0<Elem_1418936b0>;
}   // namespace f4m_1418936b0

// @f4 0x141893800
// hkArray<hkPlaneEquationUtil::IntersectionPoint,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141893810 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893810

// @f4 0x141893860
// hkArray<hkPlaneEquationUtil::VisitedEdge,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141893870 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_2(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893870

// @f4 0x1418938c0
// hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418938d0 {
// addr: 0x1418938d0
// src: reasoned name (hkArray pushBack for an 8-byte element)

struct hkMemoryAllocator_1418938d0;

extern hkMemoryAllocator_1418938d0 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator_1418938d0& alloc, void* array, int sizeElem);

struct hkArray8_1418938d0 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_pushBack_3(hkArray8_1418938d0* array, const uint64_t* value)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);
    new (array->m_data + array->m_size) uint64_t(*value);
    array->m_size++;
}
}   // namespace f4m_1418938d0
