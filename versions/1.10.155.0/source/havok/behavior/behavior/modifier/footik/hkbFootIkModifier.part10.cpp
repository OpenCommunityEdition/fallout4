#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>

// @f4 0x141edcc00
// hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>::~hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141edcc10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141edcc10)

struct hkMemoryAllocator_141edcc10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141edcc10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141edcc10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141edcc10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141edcc10<Elem_141edcc10>;
}   // namespace f4m_141edcc10

// @f4 0x141edd120
// hkArrayBase<hkbFootIkModifier::InternalLegData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141edd130 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141edd130)

struct hkMemoryAllocator_141edd130 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141edd130 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141edd130 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141edd130& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141edd130<Elem_141edd130>;
}   // namespace f4m_141edd130

// @f4 0x141edd260
// hkArrayBase<hkbFootIkModifier::InternalLegData>::_reserve   hkarray.inl:76
namespace f4m_141edd270 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd270
{
    uint32_t value;
};

struct HashTable_141edd270
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot_141edd270* hkArrayBase_reserve(HashTable_141edd270* table, HashSlot_141edd270* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141edd270

// @f4 0x141edd2b0
// hkArrayBase<hkbFootIkModifier::Leg>::_reserve   hkarray.inl:76
namespace f4m_141edd2c0 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd2c0
{
    uint32_t value;
};

struct HashTable_141edd2c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*, void*, HashTable_141ed2640*, int, int);

HashSlot_141edd2c0* hkArrayBase_reserve_2(HashTable_141edd2c0* table, HashSlot_141edd2c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141ed2640*>(slot), key, reinterpret_cast<HashTable_141ed2640*>(table), capacity, 0x90);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141edd2c0

// @f4 0x141edd450
// hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141edd460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141edd460)

struct hkMemoryAllocator_141edd460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141edd460 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141edd460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141edd460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141edd460<Elem_141edd460>;
}   // namespace f4m_141edd460
