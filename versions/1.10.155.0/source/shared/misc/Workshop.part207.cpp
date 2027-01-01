#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14023f020
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_14023f030 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_14023f030

// @f4 0x14023f440
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_14023f450 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace f4m_14023f450

// @f4 0x14023f6c0
// BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f6d0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
}
}   // namespace f4m_14023f6d0
