#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsbasicstreamer.h"

void BSStreamer::ScrapAllocator::Allocate() {
    MemoryManager *manager = &MemoryManager::Instance();
    BufferA = static_cast<unsigned char *>(manager->GetThreadScrapHeap()->Allocate(uiSize, 8));
}

void BSStreamer::ScrapAllocator::Free() {
    if (!BufferA)
        return;
    ScrapHeap *pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pScrapHeap->Deallocate(BufferA);
}
