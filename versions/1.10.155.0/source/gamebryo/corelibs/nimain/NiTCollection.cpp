#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"

namespace NiBSScrapAdapter {

void *AllocateFromBSScrap(unsigned int auiSize) {
    ScrapHeap *pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (pThreadScrapHeap)
        return pThreadScrapHeap->Allocate(auiSize, 8);
    return 0;
}

void DeallocateFromScrap(void *apBuffer) {
    ScrapHeap *pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (apBuffer && pThreadScrapHeap)
        pThreadScrapHeap->Deallocate(apBuffer);
}

}  // namespace NiBSScrapAdapter
