#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <malloc.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x14060bb60
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bb70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bb70

// @f4 0x14060bb80
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::BSTArray<TESNPC *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bb90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bb90

// @f4 0x14060ca60
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::~BSTArray<TESNPC *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060ca70 {
struct TESNPC;  // TESNPC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESNPCPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14060ca70

// @f4 0x14060e3d0
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e3e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_12(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14060e3e0

// @f4 0x14060e700
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e710 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace f4m_14060e710

// @f4 0x14060ea00
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060ea10 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESNPCPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060ea10

// @f4 0x14060fb10
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fb20 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESNPCPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESNPC*));
}
}   // namespace f4m_14060fb20

// @f4 0x140610530
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140610540 {
void BSTArray_Remove_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140610540
