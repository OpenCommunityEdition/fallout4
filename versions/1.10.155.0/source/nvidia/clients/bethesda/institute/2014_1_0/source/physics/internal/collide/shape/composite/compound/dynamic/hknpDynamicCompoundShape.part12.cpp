#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>

// @f4 0x14153add0
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::~DefaultDynamicStorage<hkcdDynamicTree::Codec32>
namespace f4m_14153ade0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DefaultDynamicStorage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153ade0

// @f4 0x14153aef0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::~DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>
namespace f4m_14153af00 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DynamicStorage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153af00

// @f4 0x14153afc0
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14153afd0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153afd0

// @f4 0x14153bbb0
// hkArrayBase<hkcdDynamicTree::Codec32>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14153bbc0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_14153bbc0

// @f4 0x14153be00
// hkArrayBase<hkcdDynamicTree::Codec32>::_expandBy   hkarray.inl:351
namespace f4m_14153be10 {
// src: reasoned name
struct Element20 {
    char unknown00[0x20];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData20 {
    Element20* data;
    int size;
    int capacity;

    Element20* hkArrayBase_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element20* ArrayData20::hkArrayBase_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element20));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_14153be10

// @f4 0x14153bf80
// hkArrayBase<hkcdDynamicTree::Codec32>::_reserve   hkarray.inl:76
namespace f4m_14153bf90 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153bf90

// @f4 0x14153c0c0
// hkArrayBase<hkcdDynamicTree::Codec32>::_reserveExactly   hkarray.inl:65
namespace f4m_14153c0d0 {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, arg4, 0x20);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_14153c0d0

// @f4 0x14153c3f0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::allocateNode   hkcddynamictreestorages.h:190
namespace f4m_14153c400 {
// A 32-byte slot; free slots link through their first word.
struct Slot_14153c400
{
    uint16_t next;
    uint8_t  unk02[0x1E];
};

struct Pool_14153c400
{
    uint16_t hkcdDynamicTree_DynamicStorage_allocateNode();
    void     hkcdDynamicTree_DynamicStorage_reserveNodes(uint32_t* added, uint32_t count); // grows the pool

    Slot_14153c400* slots;    // 0x00
    uint64_t        unk08;
    uint16_t        freeHead; // 0x10
};

// Takes a slot off the free list, growing the pool when it is empty; returns its index.
uint16_t Pool_14153c400::hkcdDynamicTree_DynamicStorage_allocateNode()
{
    if (freeHead == 0)
    {
        uint32_t added;
        hkcdDynamicTree_DynamicStorage_reserveNodes(&added, 1);
    }
    uint16_t index = freeHead;
    freeHead = slots[index].next;
    return index;
}
}   // namespace f4m_14153c400

// @f4 0x14153c6f0
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14153c700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153c700

// @f4 0x14153cc10
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14153cc20 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 32-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element14153cc20
{
    char data[0x20];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14153cc20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14153cc20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14153cc20 : public hkArrayBase14153cc20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray14153cc20<Element14153cc20>;
}   // namespace f4m_14153cc20

// @f4 0x14153d080
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::getNodeCapacity   hkcddynamictreestorages.h:145
namespace f4m_14153d090 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdDynamicTree_DynamicStorage_getNodeCapacity(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d090

// @f4 0x14153d0a0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::getNodesBuffer   hkcddynamictreestorages.h:144
namespace f4m_14153d0b0 {
__int64 hkcdDynamicTree_DynamicStorage_getNodesBuffer(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14153d0b0

// @f4 0x14153d0b0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::getNodesBuffer   hkcddynamictreestorages.h:143
namespace f4m_14153d0c0 {
__int64 hkcdDynamicTree_DynamicStorage_getNodesBuffer_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14153d0c0

// @f4 0x14153d0d0
// hkcdDynamicTree::Codec32::getParent   hkcddynamictreecodecs.h:129
namespace f4m_14153d0e0 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int hkcdDynamicTree_Codec32_getParent(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_14153d0e0

// @f4 0x14153d100
// hkArrayBase<hkcdDynamicTree::Codec32>::getSize   hkarray.inl:41
namespace f4m_14153d110 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d110

// @f4 0x141541580
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::releaseAll   hkcddynamictreestorages.h:147
namespace f4m_141541590 {
// A dynamic array of 32-byte records: block pointer at +0x0, size at +0x8, a capacity word
// at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block),
// and a short tail field at +0x10.
struct Container {
    void* elements;         // +0x00
    unsigned int size;      // +0x08
    int capacity;           // +0x0C
    unsigned short field10; // +0x10
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager hkContainerHeapAllocator_s_alloc;

// Empties the array: releases the record block when the capacity word says one was
// allocated, then resets the array to the empty state.
void hkcdDynamicTree_DynamicStorage_releaseAll(Container* a1) {
    a1->size = 0;
    if (a1->capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vfptr->Free(&hkContainerHeapAllocator_s_alloc, a1->elements, (a1->capacity & 0x3FFFFFFF) * 32);
    }
    a1->elements = 0;
    a1->capacity = (int)0x80000000;
    a1->field10 = 0;
}
}   // namespace f4m_141541590

// @f4 0x141541860
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141541870 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141541870

// @f4 0x141541920
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141541930 {
extern "C" void hkArrayUtil_reserve(void* self, const float* value, void* param_r8, uint32_t param_r9d, uint32_t param_stack);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct FUN_141541930_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* hkArray_reserveExactly(FUN_141541930_Struct* self, void* out, int32_t count)
{
    int32_t value = (int32_t)(self->unk0c & 0x3FFFFFFF);
    if (value < count) {
        hkArrayUtil_reserve(out, &hkContainerHeapAllocator_s_alloc, self, (uint32_t)count, 0x20);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace f4m_141541930

// @f4 0x141541970
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::reserveLeaves   hkcddynamictreestorages.h:150
namespace f4m_141541980 {
void hkcdDynamicTree_DynamicStorage_reserveNodes(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes(object, result, count * 2);
    return result;
}
}   // namespace f4m_141541980

// @f4 0x141541b40
// hkcdDynamicTree::Codec32::setChild   hkcddynamictreecodecs.h:122
namespace f4m_141541b50 {
// src: reasoned - writes an indexed 16-bit slot after fourteen leading slots.
void SetIndexedWord(unsigned short* values, int index, unsigned short value)
{
    values[static_cast<__int64>(index) + 14] = value;
}
}   // namespace f4m_141541b50

// @f4 0x141541db0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::tryAllocateNode   hkcddynamictreestorages.h:201
namespace f4m_141541dc0 {
uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes(uint64_t, uint64_t, uint64_t);

uint16_t hkcdDynamicTree_DynamicStorage_tryAllocateNode(int64_t *argument1,int *argument2)



{

  uint16_t value1;

  int value2;

  int *value3;

  uint8_t auStackX_8 [8];

  

  if ((short)argument1[2] == 0) {

    value3 = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value2 = *value3;

    *argument2 = value2;

    if (value2 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value1 = *(uint16_t *)(argument1 + 2);

  *(uint16_t *)(argument1 + 2) = *(uint16_t *)((uint64_t)value1 * 0x20 + *argument1);

  return value1;

}
}   // namespace f4m_141541dc0
