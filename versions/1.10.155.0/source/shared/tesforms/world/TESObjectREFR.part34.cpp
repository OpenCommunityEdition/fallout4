#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x14041ad10
// Find<BSTEventSink<BSAnimationGraphEvent> *,ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *,BSTEventSink<BSAnimationGraphEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent> *>   bstarrayalg.h:197
namespace f4m_14041ad20 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_4(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, uint32_t start, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ad20

// @f4 0x14041ad60
// Find<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent> *>   bstarrayalg.h:220
namespace f4m_14041ad70 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_5(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ad70

// @f4 0x1404223b0
// IsInArray<BSTEventSink<BSAnimationGraphEvent> *,ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *,BSTEventSink<BSAnimationGraphEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent>   bstarrayalg.h:305
namespace f4m_1404223c0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404223c0

// @f4 0x140422410
// IsInArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent> *>   bstarrayalg.h:310
namespace f4m_140422420 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422420

// @f4 0x140424af0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140424b00 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_ctor_3(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140424b00

// @f4 0x140426480
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::~BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140426490 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140426490

// @f4 0x1404293a0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1404293b0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_10(BSTEventSinkBSAnimationGraphEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_Add_10(BSTEventSinkBSAnimationGraphEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAnimationGraphEvent**>(data)[index]) BSTEventSinkBSAnimationGraphEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404293b0

// @f4 0x140429be0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140429bf0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace f4m_140429bf0

// @f4 0x140429ca0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140429cb0 {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSAnimationGraphEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSAnimationGraphEvent*));
}
}   // namespace f4m_140429cb0

// @f4 0x14042a0e0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14042a0f0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAnimationGraphEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a0f0

// @f4 0x14042a170
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14042a180 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a180

// @f4 0x14042a9b0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14042a9c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14042a9c0

// @f4 0x14042b870
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14042b880 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14042b880 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14042b880::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14042b880

// @f4 0x14042bea0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14042beb0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAnimationGraphEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace f4m_14042beb0

// @f4 0x14042e1a0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14042e1b0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    size -= count;
}
}   // namespace f4m_14042e1b0

// @f4 0x14042f9b0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14042f9c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042f9c0

// @f4 0x14042fa40
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_14042fa50 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint64_t** BSTArray_end_5(uint64_t** result);
};

uint64_t** Object::BSTArray_end_5(uint64_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    *result = entries + count;
    return result;
}
}   // namespace f4m_14042fa50
