#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkcdRay.h"

// @f4 0x1401053c0
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::BSTArray<TESObjectCELL *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1401053d0 {
class TESObjectREFR;
struct ScrapHeap;
struct AllocatorFunctorVTable;
struct ScrapReferenceArray;

extern const AllocatorFunctorVTable DAT_142c49db8;

struct ScrapReferenceStorage
{
    ScrapHeap* heap;
    TESObjectREFR** entries;
    uint32_t capacity;
};

struct ScrapReferenceArray
{
    ScrapReferenceStorage storage;
    uint32_t size;
};

struct AllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    ScrapReferenceArray* array;
};

uint32_t* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, AllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

ScrapReferenceArray* BSTArray_ctor_3(ScrapReferenceArray* array, uint32_t capacity)
{
    array->storage.heap = 0;
    array->storage.entries = 0;
    array->storage.capacity = 0;
    BSTArrayBase_ctor(&array->size);

    AllocatorFunctor allocator = { &DAT_142c49db8, array };
    BSTArrayBase_InitialReserve(&array->size, &allocator, capacity, sizeof(TESObjectREFR*));
    return array;
}
}   // namespace f4m_1401053d0

// @f4 0x140105430
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140105440 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140105440
