#include "bscore/abstractheap.h"
#include "bscore/heapblocks.h"
#include "bscore/memorydefs.h"

AbstractHeap::~AbstractHeap() {}

const char *AbstractHeap::GetName() const {
    return pName;
}

unsigned int AbstractHeap::GetPageSize() const {
    return iPageSize;
}

unsigned __int64 AbstractHeap::CreateMorePages(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return 0;
}

unsigned __int64 AbstractHeap::CleanExtraPages(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return 0;
}

void AbstractHeap::DecommitPages(HeapBlock *apHeapBlock) {}

void AbstractHeap::CommitPages(HeapBlock *apHeapBlock, unsigned int auiValue) {}

void *AbstractHeap::AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return BaseAllocate(auiSize, auiAlignment, true);
}

void *AbstractHeap::TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return BaseAllocate(auiSize, auiAlignment, false);
}

void AbstractHeap::AddBlockToList(HeapBlock *apNewBlock) {
    if (pBlockTail)
        apNewBlock->SetPrev(pBlockTail);
    else
        pBlockHead = apNewBlock;
    pBlockTail = apNewBlock;
}

bool AbstractHeap::ShouldTrySmallBlockPools(unsigned __int64 auiSize, MEM_CONTEXT aeContext) {
    return true;
}
