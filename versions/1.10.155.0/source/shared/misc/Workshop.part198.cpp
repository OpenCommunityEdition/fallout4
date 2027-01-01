#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140233db0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:43
namespace f4m_140233dc0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140233dc0

// @f4 0x140233ee0
// BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140233ef0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140233ef0
