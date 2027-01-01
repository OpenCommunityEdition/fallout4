#include <windows.h>
#include "bscore/bssmallblockallocator.h"
#include "bscore/compactingstore.h"
#include "bscore/compactingstorecommon.h"
#include "bscore/memorymanager.h"
#include "bscore/memorymanager.local.h"
#include "bscore/memoryreportingstructs.h"

namespace MemoryManagement {

PMPEventSource::~PMPEventSource() {}

}  // namespace MemoryManagement

unsigned int MemoryManager::QTotalPools() {
    if (pSmallBlockAllocator)
        return pSmallBlockAllocator->QTotalPools();
    return 0;
}

void MemoryManager::AddPool(unsigned int aiBlockSize, unsigned int aiPoolSize, char *apDesc, unsigned int aiInitialSize) {}

void MemoryManager::DeallocateCompactable(CompactingStore::HandleType &arHandle) {
    if (pCompactingStore)
        pCompactingStore->Deallocate(0, false, arHandle);
}

void MemoryManager::DeallocateCompactablePinned(void *apPtr) {
    if (pCompactingStore)
        pCompactingStore->DeallocatePinned(0, false, apPtr);
}

void MemoryManager::DoSystemDeallocation(void *apMem, bool abAlignmentRequired) {
    if (abAlignmentRequired)
        _aligned_free(apMem);
    else
        free(apMem);
}

void MemoryManager::GetPoolStoreStats(MemoryStats *apStats) {
    if (pSmallBlockAllocator)
        pSmallBlockAllocator->GetMemoryStats(apStats);
}
