#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14179a2d0
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a2e0 {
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
}   // namespace f4m_14179a2e0

// @f4 0x14179a330
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a340 {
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

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_14179a340

// @f4 0x14179a490
// hkArrayBase<hkRadixSort::SortData32>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a4a0 {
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

void hkArrayBase_clearAndDeallocate_3(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_14179a4a0

// @f4 0x14179a5e0
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *>::_pushBack   hkarray.inl:274
namespace f4m_14179a5f0 {
class hkMemoryAllocator;

struct hkAabb16;

// src: PC_PDB_2019 (hknpHybridAabbTree<KeyType, ValueType, AabbType>::Node)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree
{
public:
	struct Node;
};
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node hknpHybridAabbTreeNode;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14179a5f0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<hknpHybridAabbTreeNode*>::_pushBack(hkMemoryAllocator& alloc, hknpHybridAabbTreeNode* const& e);
}   // namespace f4m_14179a5f0

// @f4 0x14179a710
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *>::_reserve   hkarray.inl:76
namespace f4m_14179a720 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;

struct HashSlot_14179a720
{
    uint32_t value;
};

struct HashTable_14179a720
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

HashSlot_14179a720* hkArrayBase_reserve(HashTable_14179a720* table, HashSlot_14179a720* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14179a7c0*)slot, key, (HashTable_14179a7c0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a720

// @f4 0x14179a800
// hkArrayBase<hkRadixSort::SortData32>::_reserve   hkarray.inl:76
namespace f4m_14179a810 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;
struct HashSlot_14179a720;
struct HashTable_14179a720;

struct HashSlot_14179a810
{
    uint32_t value;
};

struct HashTable_14179a810
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

HashSlot_14179a810* hkArrayBase_reserve_4(HashTable_14179a810* table, HashSlot_14179a810* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14179a7c0*)((HashSlot_14179a720*)slot), key, (HashTable_14179a7c0*)((HashTable_14179a720*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a810

// @f4 0x14179a860
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *>::_setSize   hkarray.inl:310
namespace f4m_14179a870 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14179a870 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14179a870
template <>
void hkArrayBase<Elem_14179a870>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14179a870)));
    }
    m_size = n;
}
}   // namespace f4m_14179a870

// @f4 0x14179a920
// hkArrayBase<hkRadixSort::SortData32>::_setSize   hkarray.inl:310
namespace f4m_14179a930 {
class hkMemoryAllocator;

struct hkResult {
    hkResult() {}

    int m_enum;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem);
};

class hkRadixSort {
public:
    struct SortData32 {
        uint32_t m_key;
        uint32_t m_userData;
    };
};

template <typename T>
class hkArrayBase {
public:
    void _setSize(hkMemoryAllocator& alloc, int size);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x14179a930
template <>
void hkArrayBase<hkRadixSort::SortData32>::_setSize(hkMemoryAllocator& alloc, int size)
{
    int capacity = getCapacity();
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkRadixSort::SortData32));
    }
    m_size = size;
}
}   // namespace f4m_14179a930
