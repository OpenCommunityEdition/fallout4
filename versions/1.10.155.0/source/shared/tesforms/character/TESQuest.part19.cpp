#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <type_traits>
#include <atomic>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include <stdlib.h>
#include <emmintrin.h>
#include "NiPointer.h"

// @f4 0x1405e54f0
// BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>::Add<TESFile *,unsigned int>   bstarray.inl:641
namespace f4m_1405e5500 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_9(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_1405e5500

// @f4 0x1405ed500
// BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405ed510 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_15(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405ed510

// @f4 0x1405ee9c0
// BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405ee9d0 {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFileUintArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405ee9d0

// @f4 0x1405f2020
// BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f2030 {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFileUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESFile*,uint>) */);
}
}   // namespace f4m_1405f2030

// @f4 0x1405f2b10
// BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2b20 {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFileUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2b20

// @f4 0x1405f3710
// BSTArray<BSTTuple<TESFile *,unsigned int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f3720 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_12()
{
}
}   // namespace f4m_1405f3720
