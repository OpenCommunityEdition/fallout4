#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1402e6100
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTrai   bstarray.inl:43
namespace f4m_1402e6110 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1402e6110

// @f4 0x1402e6130
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::HandleEntry,1>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::HandleEntry,   bstsmallarray.inl:129
namespace f4m_1402e6140 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1402e6140

// @f4 0x1402e6690
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::HandleEntry::`scalar deleting destructor'
namespace f4m_1402e66a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSQueuedResourceCollection_HandleEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSQueuedResourceCollection_HandleEntry_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e66a0

// @f4 0x1402e68c0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::AddUninitialized   bstarray.inl:731
namespace f4m_1402e68d0 {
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
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1402e68d0
