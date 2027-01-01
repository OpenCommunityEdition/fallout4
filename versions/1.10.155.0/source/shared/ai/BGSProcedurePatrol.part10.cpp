#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x1406f1450
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::ConstructItems<BSPathingLocation const &>   bstarray.inl:1352
namespace f4m_1406f1460 {
void BSPathingLocation_ctor(void* item, void* context);

struct Item
{
    uint8_t unk00[0x30];
};

struct Owner
{
    uint8_t unk00[8];
    Item* items;
};

void BSTArray_ConstructItems(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    uint64_t wideIndex = index;
    Item* item = (Item*)((uint8_t*)owner->items + (wideIndex * 3) * 16);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item)
            BSPathingLocation_ctor(item, context);
        item = (Item*)((uint8_t*)item + 0x30);
    }
}
}   // namespace f4m_1406f1460

// @f4 0x1406f1630
// BSScrapArray<BSPathingLocation>::BSScrapArray<BSPathingLocation>   bsscraparray.inl:35
namespace f4m_1406f1640 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_1406f1640 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

struct Functor_1406f1640 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_1406f1640* BSScrapArray_ctor(BSScrapArrayAllocator_1406f1640* self, uint32_t count)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->array);
    Functor_1406f1640 functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 0x30);
    return self;
}
}   // namespace f4m_1406f1640

// @f4 0x1406f16a0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::BSTArray<BSPathingLocation,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1406f16b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* size);
bool BSTArrayBase_InitialReserve(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* BSTArray_ctor(ScrapRecordArray* array, uint32_t initialCapacity)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    BSTArrayBase_InitialReserve(array, &allocator, initialCapacity, elementSize);
    return array;
}
}   // namespace f4m_1406f16b0

// @f4 0x1406f1820
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::~BSTArray<BSPathingLocation,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1406f1830 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_1406f1830

// @f4 0x1406f1c90
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1406f1ca0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BSPathingLocation_ctor(void* a_elem, const void* a_src);

struct Functor_1406f1ca0 {
    void* vftable;
    void* m_allocator;
};

struct Array_1406f1ca0 {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_Add_3(Array_1406f1ca0* a_this, const void* a_src) {
    Functor_1406f1ca0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x30);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) * 0x30);
    if (elem) {
        BSPathingLocation_ctor(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_1406f1ca0

// @f4 0x1406f1d90
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406f1da0 {
struct BSPathingLocation;  // BSPathingLocation
class ScrapHeap;

// BSTArray<BSPathingLocation, BSScrapArrayAllocator>
struct BSPathingLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSPathingLocation) */);
}
}   // namespace f4m_1406f1da0

// @f4 0x1406f1dd0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406f1de0 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1406f1de0

// @f4 0x1406f1f30
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406f1f40 {
void BSPathingLocation_dtor(void* element);

struct Element48_1406f1f40
{
    uint8_t unk00[0x30];
};

struct ElementOwner_1406f1f40
{
    void* unk00;
    Element48_1406f1f40* elements;
};

void BSTArray_DestructItems(ElementOwner_1406f1f40* owner, uint32_t index, uint32_t count)
{
    Element48_1406f1f40* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSPathingLocation_dtor(element);
        ++element;
    }
}
}   // namespace f4m_1406f1f40

// @f4 0x1406f1fd0
// PatrolRefData::GetTimeAtRef   packagedatapatrol.h:100
namespace f4m_1406f1fe0 {
struct UnkObject {
    float unk00;
};

float PatrolRefData_GetTimeAtRef(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1406f1fe0

// @f4 0x1406f1fe0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406f1ff0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 48);
}
}   // namespace f4m_1406f1ff0

// @f4 0x1406f2080
// BGSProcessContext::QLoadIntoFurniture   bgsprocesscontext.h:273
namespace f4m_1406f2090 {
struct Inner1406f2090 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    uint8_t value;
};

struct Outer1406f2090 {
    Inner1406f2090* inner;
};

uint8_t BGSProcessContext_QLoadIntoFurniture(const Outer1406f2090* self)
{
    return self->inner->value;
}
}   // namespace f4m_1406f2090

// @f4 0x1406f2090
// BGSProcessParams::QLoadIntoFurniture   bgsprocesscontext.h:187
namespace f4m_1406f20a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
};

unsigned int BGSProcessParams_QLoadIntoFurniture(UnkObject* self) {
    return self->unk34;
}
}   // namespace f4m_1406f20a0

// @f4 0x1406f20e0
// BSPathingLocation::QUnused   bspathinglocation.h:128
namespace f4m_1406f20f0 {
struct Self1406f20f0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t flags;
};

bool BSPathingLocation_QUnused(const Self1406f20f0* self)
{
    return (self->flags & 2) > 0;
}
}   // namespace f4m_1406f20f0

// @f4 0x1406f20f0
// BGSProcessContext::SetProcedureControlsSpeedAtPathEnd   bgsprocesscontext.h:286
namespace f4m_1406f2100 {
struct PointerAtStart {
  char *pointer;
};

char *BGSProcessContext_SetProcedureControlsSpeedAtPathEnd(PointerAtStart *object) {
  char *target = object->pointer;
  target[0x33] = 1;
  return target;
}
}   // namespace f4m_1406f2100

// @f4 0x1406f2100
// BGSProcessParams::SetProcedureControlsSpeedAtPathEnd   bgsprocesscontext.h:196
namespace f4m_1406f2110 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
    uint8_t unk33;
};

void BGSProcessParams_SetProcedureControlsSpeedAtPathEnd(UnkObject* self) {
    self->unk33 = 1;
}
}   // namespace f4m_1406f2110
