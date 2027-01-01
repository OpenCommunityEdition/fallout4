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

// @f4 0x14179a390
// hkArrayBase<BuildWorkStruct>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a3a0 {
// src: PC_PDB_2019 0x14179a3a0

struct hkMemoryAllocator_14179a3a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14179a3a0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14179a3a0(hkArrayBase_14179a3a0* self, hkMemoryAllocator_14179a3a0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14179a3a0

// @f4 0x14179a3e0
// hkArrayBase<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a3f0 {
// src: PC_PDB_2019 0x14179a3f0

struct hkMemoryAllocator_14179a3f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14179a3f0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14179a3f0(hkArrayBase_14179a3f0* self, hkMemoryAllocator_14179a3f0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14179a3f0

// @f4 0x14179a430
// hkArrayBase<OptimizeStruct>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a440 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14179a440)

struct hkMemoryAllocator_14179a440 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14179a440 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_14179a440 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14179a440& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14179a440<Elem_14179a440>;
}   // namespace f4m_14179a440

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

// @f4 0x14179a4f0
// hkArrayBase<UpdateWorkStruct>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14179a500 {
// src: PC_PDB_2019 0x14179a500

struct hkMemoryAllocator_14179a500 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14179a500 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14179a500(hkArrayBase_14179a500* self, hkMemoryAllocator_14179a500* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14179a500

// @f4 0x14179a540
// hkArrayBase<BuildWorkStruct>::_expandOne   hkarray.inl:361
namespace f4m_14179a550 {
// src: PC_PDB_2019 0x14179a550
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct BuildWorkStruct
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14179a550
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<BuildWorkStruct>;
}   // namespace f4m_14179a550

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

// @f4 0x14179a690
// hkArrayBase<UpdateWorkStruct>::_pushBack   hkarray.inl:274
namespace f4m_14179a6a0 {
struct RecordArray_14179c500;

struct Object_14179a6a0 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
};

struct EntryArray_14179a6a0 {
    Object_14179a6a0* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};
void hkArrayUtil_reserveMore(void*,RecordArray_14179c500*,uint32_t);

void hkArrayBase_pushBack_2(EntryArray_14179a6a0* array, void* lock, const Object_14179a6a0* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (RecordArray_14179c500*)array, 0x18);

    Object_14179a6a0* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk04 = entry->unk04;
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
        slot->unk10 = entry->unk10;
        slot->unk14 = entry->unk14;
    }
    ++array->size;
}
}   // namespace f4m_14179a6a0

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

// @f4 0x14179a760
// hkArrayBase<BuildWorkStruct>::_reserve   hkarray.inl:76
namespace f4m_14179a770 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;
struct HashSlot_14179a720;
struct HashTable_14179a720;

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
void hkArrayUtil_reserve(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

HashSlot* hkArrayBase_reserve_2(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14179a7c0*)((HashSlot_14179a720*)slot), key, (HashTable_14179a7c0*)((HashTable_14179a720*)table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a770

// @f4 0x14179a7b0
// hkArrayBase<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData>::_reserve   hkarray.inl:76
namespace f4m_14179a7c0 {
struct HashSlot_14179a7c0
{
    uint32_t value;
};

struct HashTable_14179a7c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14179a7c0* slot, void* key, HashTable_14179a7c0* table, int capacity, int mode);

HashSlot_14179a7c0* hkArrayBase_reserve_3(HashTable_14179a7c0* table, HashSlot_14179a7c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a7c0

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

// @f4 0x14179a8c0
// hkArrayBase<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData>::_setSize   hkarray.inl:310
namespace f4m_14179a8d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14179a8d0 {
    uint8_t unk00[20];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14179a8d0
template <>
void hkArrayBase<Elem_14179a8d0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14179a8d0)));
    }
    m_size = n;
}
}   // namespace f4m_14179a8d0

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
