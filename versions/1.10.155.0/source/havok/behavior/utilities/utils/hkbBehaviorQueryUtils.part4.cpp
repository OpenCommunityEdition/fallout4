#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <windows.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a81590
// hkPointerMap<hkbNode *,bool,hkContainerHeapAllocator>::~hkPointerMap<hkbNode *,bool,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141a815a0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141a815a0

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

// @f4 0x141a817b0
// hkArrayBase<hkbAssetBundle const *>::_pushBack   hkarray.inl:274
namespace f4m_141a817c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbAssetBundle;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a817c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkbAssetBundle*>::_pushBack(hkMemoryAllocator& alloc, const hkbAssetBundle* const& t);
}   // namespace f4m_141a817c0

// @f4 0x141a81800
// hkArrayBase<hkbAssetBundleStringData>::_reserve   hkarray.inl:76
namespace f4m_141a81810 {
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

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a81810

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

// @f4 0x141a81940
// hkArrayBase<hkbAssetBundle const *>::_reserveExactly   hkarray.inl:65
namespace f4m_141a81950 {
// src: placeholder name hkArrayBase_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141a81950 {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141a81950::hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141a81950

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

// @f4 0x141a81dd0
// hkArray<hkbAssetBundle const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a81de0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_141a81de0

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

// @f4 0x141a820b0
// hkArray<hkbAssetBundle const *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141a820c0 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkbAssetBundle;

// src: PC_PDB_2019 0x141a820c0
template <>
hkResult hkArray<const hkbAssetBundle*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(const hkbAssetBundle*));
    return HK_SUCCESS;
}
}   // namespace f4m_141a820c0
