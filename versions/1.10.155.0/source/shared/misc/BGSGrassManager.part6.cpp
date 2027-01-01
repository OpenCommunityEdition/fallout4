#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x140196480
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_140196490 {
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
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_140196490
