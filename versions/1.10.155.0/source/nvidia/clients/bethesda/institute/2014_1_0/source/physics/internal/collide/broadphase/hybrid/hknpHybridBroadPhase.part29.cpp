#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x14179f0a0
// hkArray<BuildWorkStruct,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14179f0b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14179f0b0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14179f0b0 {
    uint8_t unk00[24];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14179f0b0
template <>
hkResult hkArray<Elem_14179f0b0, Alloc_14179f0b0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14179f0b0::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f0b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14179f0b0

// @f4 0x14179f100
// hkArray<hknpBodyId,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14179f110 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_14179f110
{
    uint32_t value;
};

struct HashTable_14179f110
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14179a7c0*, void*, HashTable_14179a7c0*, int, int);

HashSlot_14179f110* hkArray_reserve(HashTable_14179f110* table, HashSlot_14179f110* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_14179a7c0*>((HashSlot_1414e1450*)slot), &hkContainerTempAllocator_s_alloc, reinterpret_cast<HashTable_14179a7c0*>((HashTable_1414e1450*)table), capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179f110

// @f4 0x14179f2d0
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerTempAllocator>::setSize   hkarray.h:348
namespace f4m_14179f2e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14179f2e0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14179f2e0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x14179f2e0
template <>
void hkArray<Elem_14179f2e0, Alloc_14179f2e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f2e0::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f2e0)));
    }
    m_size = n;
}
}   // namespace f4m_14179f2e0

// @f4 0x14179f330
// hkArray<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData,hkContainerTempAllocator>::setSize   hkarray.h:348
namespace f4m_14179f340 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14179f340 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14179f340 {
    uint8_t unk00[20];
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

// src: PC_PDB_2019 0x14179f340
template <>
void hkArray<Elem_14179f340, Alloc_14179f340>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f340::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f340)));
    }
    m_size = n;
}
}   // namespace f4m_14179f340

// @f4 0x14179f390
// hkArray<hkRadixSort::SortData32,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14179f3a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14179f3a0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_14179f3a0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x14179f3a0
template <>
void hkArray<Elem_14179f3a0, Alloc_14179f3a0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14179f3a0::get(), this, newCap, static_cast<int>(sizeof(Elem_14179f3a0)));
    }
    m_size = n;
}
}   // namespace f4m_14179f3a0
