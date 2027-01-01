#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsbasicstreamer.h"

void BSStreamer::ScrapAllocator::Allocate() {
    MemoryManager * manager = &MemoryManager::Instance();
    unsigned int count = uiSize;
    BufferA = static_cast<unsigned char *>(manager->GetThreadScrapHeap()->Allocate(count, 8));
}
