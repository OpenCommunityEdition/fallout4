#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1409d7300
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Add<TESBoundObject *,BGSInventoryItem::Stack const &>   bstarray.inl:641
namespace f4m_1409d7310 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BGSInventoryItem_ctor(void* a1, void* a2, void* a3);

struct Functor_1409d7310 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_5(void* pThis, void* a2, void* a3) {
    Functor_1409d7310 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
        if (elem) {
            BGSInventoryItem_ctor(elem, a2, a3);
        }
    }
    return idx;
}
}   // namespace f4m_1409d7310

// @f4 0x1409d74f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<BGSInventoryItem const &>   bstarray.inl:1352
namespace f4m_1409d7500 {
void BGSInventoryItem_ctor_2(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_ConstructItems(SlotArray* array, uint32_t index, uint32_t count, void* context)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            BGSInventoryItem_ctor_2(slot, context);
        ++slot;
    }
}
}   // namespace f4m_1409d7500

// @f4 0x1409d7570
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *,BGSInventoryItem::Stack const &>   bstarray.inl:1366
namespace f4m_1409d7580 {
void BGSInventoryItem_ctor(void* item, void* arg1, void* arg2);

struct Item16_1409d7580 {
    void* unk00;
    void* unk08;
};

struct ItemArrayOwner_1409d7580 {
    Item16_1409d7580* items;
};

void BSTArray_ConstructItems_2(ItemArrayOwner_1409d7580* owner, uint32_t startIndex, uint32_t count, void* arg1, void* arg2)
{
    Item16_1409d7580* item = &owner->items[startIndex];
    for (uint32_t i = 0; i < count; ++i) {
        if (item != 0) {
            BGSInventoryItem_ctor(item, arg1, arg2);
        }
        ++item;
    }
}
}   // namespace f4m_1409d7580

// @f4 0x1409dc000
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1409dc010 {
// A BSTArray of 16-byte entries: the heap block, its capacity and the element count.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Constructs the array, then reserves room for capacity entries of 16 bytes.
EntryArray* BSTArray_ctor_5(EntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InitialReserve(&array->size, &allocator, capacity, 16);
    return array;
}
}   // namespace f4m_1409dc010

// @f4 0x1409dcaa0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409dcab0 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void BGSInventoryItem_ctor_2(void* self, void* src);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

struct BSTArray_1409dcab0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" uint32_t BSTArray_Add_4(BSTArray_1409dcab0* self, void* src)
{
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->size, &functor, self->capacity, 0x10);
    functor.vtable = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 4);
        if (p != nullptr) {
            BGSInventoryItem_ctor_2(p, src);
        }
    }
    return index;
}
}   // namespace f4m_1409dcab0

// @f4 0x1409dcd30
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409dcd40 {
// BSTArray_InitialReserve_4: reserves storage for a 16-byte-element BSTArray by allocating
// through a temporary allocator functor.  src: reasoned from the vtable store.

extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t count, uint32_t itemSize);

void BSTArray_InitialReserve_4(BSTArrayHeapAllocator* p, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(p);
    BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(p + 1), functor, count, 0x10);
}
}   // namespace f4m_1409dcd40
