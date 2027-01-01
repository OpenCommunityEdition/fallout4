#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSFixedString.h"
#include <float.h>
#include <type_traits>
#include "NiAVObject.h"
#include "BSFaceGenAnimationData.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <atomic>
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include <windows.h>

// @f4 0x140e6ab60
// BSTArrayConstIterator<SubgraphIdentifier>::operator*   bstarray.inl:1602
namespace f4m_140e6ab70 {
__int64 BSTArrayConstIterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab70

// @f4 0x140e6ab80
// BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator*   bstarray.inl:1707
namespace f4m_140e6ab90 {
// Returns the pointer stored in the first slot of the object it is given.
void* BSTArrayIterator_op_times_2(void** object)
{
    return *object;
}
}   // namespace f4m_140e6ab90

// @f4 0x140e6aba0
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_140e6abb0 {
// Returns the pointer stored in the first slot of the object it is given.
void* BSTObjectArena_Iterator_op_times(void** object)
{
    return *object;
}
}   // namespace f4m_140e6abb0

// @f4 0x140e6abc0
// BSTArrayConstIterator<SubgraphIdentifier>::operator++   bstarray.inl:1627
namespace f4m_140e6abd0 {
struct Self140e6abd0 { long long value; };

Self140e6abd0* BSTArrayConstIterator_op_increment_2(Self140e6abd0* self)
{
    self->value += 8;
    return self;
}
}   // namespace f4m_140e6abd0

// @f4 0x140e6abe0
// BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator++   bstarray.inl:1729
namespace f4m_140e6abf0 {
struct Self140e6abf0 { long long value; };

Self140e6abf0* BSTArrayIterator_op_increment_2(Self140e6abf0* self)
{
    self->value += 16;
    return self;
}
}   // namespace f4m_140e6abf0

// @f4 0x140e6ac00
// BSTAtomicValue<unsigned int>::operator++   bscoremath.h:148
namespace f4m_140e6ac10 {
struct RefCounted_140e6ac10 {
    long refCount;
};

int BSTAtomicValue_op_increment(RefCounted_140e6ac10* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_140e6ac10

// @f4 0x140e6ac10
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_140e6ac20 {
// A 16-byte item stored in a block list.
struct BlockItem {
    uint64_t unk00;
    uint64_t unk08;
};

// Sixteen items followed by a link to the next block.
struct ItemBlock {
    BlockItem items[16];
    ItemBlock* next;
};

// Walks every item of a chain of blocks.
struct BlockItemIterator {
    BlockItem* current;
    ItemBlock* block;

    BlockItemIterator* BSTObjectArena_Iterator_op_increment();
};

// Steps to the next item, moving on to the next block once the current one is used up.
BlockItemIterator* BlockItemIterator::BSTObjectArena_Iterator_op_increment()
{
    ++current;
    if (current >= block->items + 16) {
        block = block->next;
        if (block)
            current = block->items;
    }
    return this;
}
}   // namespace f4m_140e6ac20

// @f4 0x140e6ac40
// BSTAtomicValue<unsigned int>::operator--   bscoremath.h:149
namespace f4m_140e6ac50 {
// src: reasoned - atomically decrements a 32-bit counter and returns its new value.
long DecrementCounter(volatile long* counter)
{
    return _InterlockedDecrement(counter);
}
}   // namespace f4m_140e6ac50
