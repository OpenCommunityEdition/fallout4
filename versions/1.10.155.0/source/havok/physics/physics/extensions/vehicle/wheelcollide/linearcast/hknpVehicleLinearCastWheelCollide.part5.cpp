#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkcdRay.h"
#include <string.h>

// @f4 0x141f9d0e0
// hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::_reserve   hkarray.inl:76
namespace f4m_141f9d0f0 {
struct HashSlot_141f94f20;
struct HashTable_141f94f20;

struct HashSlot_141f9d0f0
{
    uint32_t value;
};

struct HashTable_141f9d0f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f94f20*,void*,HashTable_141f94f20*,int,int);

HashSlot_141f9d0f0* hkArrayBase_reserve(HashTable_141f9d0f0* table, HashSlot_141f9d0f0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f94f20*)slot, key, (HashTable_141f94f20*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f9d0f0

// @f4 0x141f9d130
// hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::_setSize   hkarray.inl:310
namespace f4m_141f9d140 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f9d140 {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9d140
template <>
void hkArrayBase<Elem_141f9d140>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f9d140)));
    }
    m_size = n;
}
}   // namespace f4m_141f9d140

// @f4 0x141f9d220
// hkArray<hknpVehicleLinearCastWheelCollide::WheelState,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f9d230 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f9d230 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f9d230 {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9d230
template <>
void hkArray<Elem_141f9d230, Alloc_141f9d230>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f9d230::get(), this, newCap, static_cast<int>(sizeof(Elem_141f9d230)));
    }
    m_size = n;
}
}   // namespace f4m_141f9d230
