// @f4 0x141615260
// BSScrapArray<BSTTuple<float,NiPoint3> >::BSScrapArray<BSTTuple<float,NiPoint3> >   bsscraparray.inl:23
#include "f4_common.h"
#include "BSTArray.h"
struct BSTArrayBase;

// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};
void BSTArrayBase_ctor(BSTArrayBase*);

PointerListB* BSScrapArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
