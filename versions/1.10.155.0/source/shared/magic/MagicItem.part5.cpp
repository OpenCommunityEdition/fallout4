#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include <type_traits>
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>

// @f4 0x1400798e0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<MagicItemTraversalFunctor>   bstarray.h:688
namespace f4m_1400798e0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class EffectItem;

class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor();
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);   // 0x08

    uint64_t result;        // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const { return size == 0 ? 0 : (const T*)data; }
    const T* end() const { return size == 0 ? 0 : (const T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x1400798e0
template <>
template <>
BSContainer::ForEachResult BSTArray<EffectItem*, BSTArrayHeapAllocator>::ForEach<MagicItemTraversalFunctor>(MagicItemTraversalFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    EffectItem* const* it = begin();
    EffectItem* const* last = end();
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1400798e0

// @f4 0x140079cf0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::BSTArray<EffectItem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140079cf0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140079cf0

// @f4 0x14007a270
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::~BSTArray<EffectItem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14007a270 {
struct EffectItem;  // EffectItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectItemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14007a270

// @f4 0x14007aea0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14007aea0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14007aea0

// @f4 0x14007af00
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14007af00 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EffectItem*));
}
}   // namespace f4m_14007af00

// @f4 0x14007af70
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14007af70 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14007af70

// @f4 0x14007b480
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14007b480 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(EffectItem*));
}
}   // namespace f4m_14007b480

// @f4 0x14007b5d0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14007b5d0 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void EffectItemPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(EffectItem*));
    size -= count;
}
}   // namespace f4m_14007b5d0
