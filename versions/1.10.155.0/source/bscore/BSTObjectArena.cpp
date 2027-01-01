#include "bscore/bstobjectarena.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/scrapheap.h"

BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase() {
    pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
}

BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase(ScrapHeap *apScrapHeap) : pScrapHeap(apScrapHeap) {}

BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase() {}

void *BSTObjectArenaScrapAlloc::Allocate(unsigned int auiSize) const {
    return pScrapHeap->Allocate(auiSize, 8);
}

void BSTObjectArenaScrapAlloc::Deallocate(void *apBlock) const {
    pScrapHeap->Deallocate(apBlock);
}

void *BSTObjectArenaHeapAlloc::Allocate(unsigned int auiSize) const {
    return ourMalloc(auiSize);
}

void BSTObjectArenaHeapAlloc::Deallocate(void *apBlock) const {
    ourFree(apBlock);
}
