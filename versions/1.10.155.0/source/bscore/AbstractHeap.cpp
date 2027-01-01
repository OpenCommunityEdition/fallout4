#include <stdlib.h>
#include <string.h>
#include "bscore/abstractheap.h"
#include "bscore/heapblocks.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/memoryreportingstructs.h"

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

void AbstractHeap::InitHeap() {
    pMemHeap = static_cast<char *>(DoHeapAllocation(MemHeapSize, iCurrentSize));
    if (!pMemHeap)
        exit(0);
    BSmemset(SmallFreeListsA, 0, 256);
    BSmemset(LargeFreeTreeA, 0, 256);
}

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

void AbstractHeap::GetMemoryStats(MemoryStats *apStats) {
    apStats->pName = pName;
    apStats->uiUsedSize = static_cast<unsigned int>(iMemAllocated);
    apStats->uiCommittedSize = static_cast<unsigned int>(iCurrentSize);
    apStats->uiReservedSize = static_cast<unsigned int>(MemHeapSize);
    apStats->uiOverhead = (iNumBlocks << 5) + 680;
    apStats->uiFreeSize = static_cast<unsigned int>(iCurrentSize) - static_cast<unsigned int>(iBlockMemAllocated);
}

bool AbstractHeap::ShouldTrySmallBlockPools(unsigned __int64 auiSize, MEM_CONTEXT aeContext) {
    return true;
}

#ifdef BETAVERSION
void AbstractHeap::TogglePoolAllocations() {
    bEnablePool = !bEnablePool;
}
#endif
