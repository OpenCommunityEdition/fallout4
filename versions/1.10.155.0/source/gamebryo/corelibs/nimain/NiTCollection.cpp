#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"

namespace NiBSScrapAdapter {

void *AllocateFromBSScrap(unsigned int auiSize) {
    ScrapHeap *pscrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (pscrapHeap)
        return pscrapHeap->Allocate(auiSize, 8);
    return 0;
}

void DeallocateFromScrap(void *apBuffer) {
    ScrapHeap *pscrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (apBuffer) {
        if (pscrapHeap)
            pscrapHeap->Deallocate(apBuffer);
    }
}

}  // namespace NiBSScrapAdapter
