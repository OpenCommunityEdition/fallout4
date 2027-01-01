#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsbasicstreamer.h"

namespace BSStreamer {

void ScrapAllocator::Allocate() {
    BufferA = static_cast<unsigned char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize, 8));
}

void ScrapAllocator::Free() {
    if (BufferA)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(BufferA);
}

}  // namespace BSStreamer
