#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"

namespace NiBSScrapAdapter {

void DeallocateFromScrap(void *apBuffer) {
    ScrapHeap * pscrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (apBuffer) {
        if (pscrapHeap)
            pscrapHeap->Deallocate(apBuffer);
    }
}

}  // namespace NiBSScrapAdapter
