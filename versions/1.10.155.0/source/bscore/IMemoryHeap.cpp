#include "bscore/imemoryheap.h"

IMemoryHeap::~IMemoryHeap() {}

void *IMemoryHeap::AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return Allocate(auiSize, 0);
}

void IMemoryHeap::DeallocateAlignImpl(void *&apFreeBlock) {
    Deallocate(apFreeBlock, 0);
}

bool IMemoryHeap::ContainsBlockImpl(const void *apBlock) const {
    return PointerInHeap(apBlock);
}
