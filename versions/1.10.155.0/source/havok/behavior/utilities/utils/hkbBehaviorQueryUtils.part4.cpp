#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <windows.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a816c0
// hkArrayBase<hkbFootIkTransforms>::_expandOne   hkarray.inl:361
namespace f4m_141a816d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x141a816d0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbFootIkTransforms
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

template hkbFootIkTransforms& hkArrayBase<hkbFootIkTransforms>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_141a816d0

// @f4 0x141a81710
// hkArrayBase<hkbHandIkTransforms>::_expandOne   hkarray.inl:361
namespace f4m_141a81720 {
struct Element_141a81720
{
    uint8_t data[0xf0];
};

struct Object_141a81720
{
    Element_141a81720* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, Object_141a81720* array, uint32_t itemSize);

Element_141a81720* hkArrayBase_expandOne_2(Object_141a81720* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0xf0);

    return &array->data[array->size++];
}
}   // namespace f4m_141a81720

// @f4 0x141a81850
// hkArrayBase<hkbFootIkTransforms>::_reserve   hkarray.inl:76
namespace f4m_141a81860 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a81860 {
    uint8_t unk00[144];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a81860
template <>
hkResult hkArrayBase<Elem_141a81860>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a81860)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a81860

// @f4 0x141a818a0
// hkArrayBase<hkbHandIkTransforms>::_reserve   hkarray.inl:76
namespace f4m_141a818b0 {
struct HashSlot;
struct HashTable;

struct HashSlot_141a818b0
{
    uint32_t value;
};

struct HashTable_141a818b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

HashSlot_141a818b0* hkArrayBase_reserve_2(HashTable_141a818b0* table, HashSlot_141a818b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0xF0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a818b0

// @f4 0x141a81c00
// hkArray<hkbFootIkTransforms,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a81c10 {
// Havok container internals; the shared headers do not carry them yet.
class hkMemoryAllocator
{
public:
    virtual void* alloc(int size);
};

// Grows a container's storage.
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

// One foot IK transform set.
struct hkbFootIkTransforms
{
    uint8_t m_data[0x90];   // 0x00
};

// The heap allocator an array starts with: the block it holds.
class hkContainerHeapAllocator
{
public:
    void* m_data;   // 0x00
};

class hkbFootIkTransformArray : public hkContainerHeapAllocator
{
public:
    hkbFootIkTransforms& expandOne();

    int32_t m_size;                // 0x08
    uint32_t m_capacityAndFlags;   // 0x0c
};

// The global allocator the container growth path uses.
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141a81c10
hkbFootIkTransforms& hkbFootIkTransformArray::expandOne()
{
    if (m_size == static_cast<int32_t>(m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbFootIkTransforms));

    hkbFootIkTransforms* const p = reinterpret_cast<hkbFootIkTransforms*>(m_data) + m_size;
    ++m_size;
    return *p;
}
}   // namespace f4m_141a81c10

// @f4 0x141a81c50
// hkArray<hkbHandIkTransforms,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a81c60 {
struct Object_141a81720;

struct Element_141a81c60
{
    uint8_t data[0xf0];
};

struct Object_141a81c60
{
    Element_141a81c60* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,Object_141a81720*,uint32_t);

Element_141a81c60* hkArray_expandOne(Object_141a81c60* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (Object_141a81720*)array, 0xf0);

    return array->data + array->size++;
}
}   // namespace f4m_141a81c60

// @f4 0x141a81f90
// hkArray<hkbFootIkTransforms,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141a81fa0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a81fa0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141a81fa0 {
    uint8_t unk00[144];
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

// src: PC_PDB_2019 0x141a81fa0
template <>
hkResult hkArray<Elem_141a81fa0, Alloc_141a81fa0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a81fa0::get(), this, newCap, static_cast<int>(sizeof(Elem_141a81fa0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a81fa0

// @f4 0x141a81ff0
// hkArray<hkbHandIkTransforms,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141a82000 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a82000 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141a82000 {
    uint8_t unk00[240];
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

// src: PC_PDB_2019 0x141a82000
template <>
hkResult hkArray<Elem_141a82000, Alloc_141a82000>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a82000::get(), this, newCap, static_cast<int>(sizeof(Elem_141a82000)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a82000
