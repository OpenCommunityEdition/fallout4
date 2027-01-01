#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bssmallblockallocator.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/compactingstore.h"
#include "bscore/compactingstorecommon.h"
#include "bscore/imemoryheap.h"
#include "bscore/imemorymanagerfile.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/memorymanager.local.h"
#include "bscore/memoryreportingstructs.h"
#include "bscore/scrapheap.h"
#ifdef BETAVERSION
#include "bscore/imemorystore.h"
#include "bscore/memoryusagetracker.h"
#include "bscore/nullmemorytracker.h"
#endif

namespace { extern void *pZeroAddress; }
extern char zeroReturns[32];
#undef BS_FILE
#define BS_FILE "MemoryManager.cpp"
namespace { extern __declspec(thread) unsigned int uiinPMPCount; }
namespace ThreadLocalSettings { extern __declspec(thread) bool bAllowCleanCompactingStoreST; }
namespace ThreadLocalSettings { extern __declspec(thread) bool bReallocOnCrossPageBoundaryST; }
namespace ThreadLocalSettings { extern __declspec(thread) unsigned int uiReallocOnCrossPageBoundaryPaddingST; }
namespace ThreadLocalSettings { extern __declspec(thread) bool bEnableFailedAllocST; }

#ifdef BETAVERSION
namespace ThreadLocalSettings { extern __declspec(thread) unsigned int ThreadHeapTrackOverRideMode; }
namespace ThreadLocalSettings { extern __declspec(thread) unsigned int ThreadPoolTrackOverRideMode; }
#endif

IMemoryManagerFile::~IMemoryManagerFile() {}

IMemoryManagerFileFactory::~IMemoryManagerFileFactory() {}

#ifdef BETAVERSION
void NullMemoryTracker::OnAllocate(IMemoryStoreBase *apIMemoryStoreBase, void *apBuffer, unsigned __int64 aiValue,
                                   MEM_CATEGORY aeMEM_CATEGORY) {}

void NullMemoryTracker::OnDeallocate(IMemoryStoreBase *apIMemoryStoreBase, void *apBuffer, unsigned __int64 aiValue,
                                     MEM_CATEGORY aeMEM_CATEGORY) {}

void NullMemoryTracker::OnCommit(IMemoryStoreBase *apIMemoryStoreBase, void *apBuffer, unsigned __int64 aiValue) {}

void NullMemoryTracker::OnDecommit(IMemoryStoreBase *apIMemoryStoreBase, void *apBuffer, unsigned __int64 aiValue) {}

bool NullMemoryTracker::IsBeingWatched(char *apString, unsigned int auiValue) {
    return false;
}

void NullMemoryTracker::AddWatchedAddress(char *apString, unsigned int auiValue) {}

void NullMemoryTracker::RemoveWatchedAddress(char *apString) {}
#endif

namespace MemoryManagement {

#ifdef BETAVERSION
TrackExternalStoreEntry::TrackExternalStoreEntry() : pStore(0), pNext(0) {}

TrackExternalStoreEntry::~TrackExternalStoreEntry() {}
#endif

PMPEventSource::PMPEventSource() {}

PMPEventSource::~PMPEventSource() {}

void RegisterSink(BSTEventSink<PMPEvent> *apSink) {
    BSTSingletonImplicit<PMPEventSource>::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<PMPEvent> *apSink) {
    BSTSingletonImplicit<PMPEventSource>::QInstance().UnregisterSink(apSink);
}

}  // namespace MemoryManagement

MemoryManager::ThreadScrapHeap::ThreadScrapHeap() : Heap(ScrapHeap::QMaxMemory(), 0x20000), pNext(0) {
    OwningThread = GetCurrentThreadId();
}

unsigned int MemoryManager::QTotalPools() {
    if (pSmallBlockAllocator)
        return pSmallBlockAllocator->QTotalPools();
    return 0;
}

namespace {

void SetupZeroReturns() {
    pZeroAddress = zeroReturns;
}

}  // namespace

#ifdef BETAVERSION
void MemoryManager::InitializeTrackers() {
    AutoMemContext memContext(MC_DEBUG_DATA, true, BS_FILE, 467);
    static MemoryUsageTracker tracker;
    pUsageTracker = &tracker;
}
#endif

void MemoryManager::InitializeStandard() {
    AutoMemContext memContext(MC_CORE_STATICVARS, true, BS_FILE, 519);
    bInitialized = true;
}

void MemoryManager::SetExternalHavokAllocator(IMemoryHeap *apAllocator) {
    pExternalHavokAllocator = apAllocator;
}

void MemoryManager::GetExternalHavokAllocatorStats(MemoryStats *apStats) const {
    if (pExternalHavokAllocator)
        pExternalHavokAllocator->GetMemoryStats(apStats);
    else
        apStats->pName = 0;
}

IMemoryHeap *MemoryManager::QExternalHavokAllocator() const {
    return pExternalHavokAllocator;
}

void MemoryManager::AddPool(unsigned int aiBlockSize, unsigned int aiPoolSize, char *apDesc, unsigned int aiInitialSize) {}

void MemoryManager::CleanPools() {
    if (pSmallBlockAllocator)
        pSmallBlockAllocator->RequestDecommit();
}

void MemoryManager::CleanCompactingStore(bool abAlwaysCompact) {
    if (pCompactingStore) {
        pCompactingStore->FlushBatchDeallocates();
        if (ThreadLocalSettings::bAllowCleanCompactingStoreST)
            pCompactingStore->RequestDecommit(abAlwaysCompact);
    }
}

void MemoryManager::CompactCompactingStore() {
    if (pCompactingStore) {
        pCompactingStore->FlushBatchDeallocates();
        pCompactingStore->RequestFullCompact();
    }
}

void MemoryManager::StepCompactingStoreMerge() {
    if (pCompactingStore) {
        pCompactingStore->FlushBatchDeallocates();
        pCompactingStore->RequestStepMerge();
    }
}

void MemoryManager::DeallocateCompactable(CompactingStore::HandleType &arHandle) {
    if (pCompactingStore)
        pCompactingStore->Deallocate(0, false, arHandle);
}

void MemoryManager::BeginBatchDeallocateCompactable(CompactingStore::BatchDeallocateOperation &arBatch) {
    if (pCompactingStore)
        pCompactingStore->BeginBatchDeallocate(0, false, arBatch);
}

void MemoryManager::DeallocateCompactablePinned(void *apPtr) {
    if (pCompactingStore)
        pCompactingStore->DeallocatePinned(0, false, apPtr);
}

void *MemoryManager::DoSystemAllocation(unsigned __int64 auiSize, unsigned __int64 auiAlignment, bool abAlignmentRequired) {
    if (abAlignmentRequired)
        return _aligned_malloc(auiSize, static_cast<unsigned int>(auiAlignment));
    return malloc(auiSize);
}

void MemoryManager::DoSystemDeallocation(void *apMem, bool abAlignmentRequired) {
    if (abAlignmentRequired)
        _aligned_free(apMem);
    else
        free(apMem);
}

#ifdef BETAVERSION
void MemoryManager::CheckDelayedFreeBlocks() {}

void MemoryManager::SetCheckMemOnFree(bool abVal) {
    bCheckFreeBlocksOnFree = abVal;
}

bool MemoryManager::QCheckMemOnFree() {
    return bCheckFreeBlocksOnFree;
}
#endif

IMemoryHeap *MemoryManager::GetHeapByIndex(unsigned int aiIndex) const {
    if (aiIndex < iNumHeaps)
        return ppHeaps[aiIndex];
    if (aiIndex - iNumHeaps < iNumPhysicalHeaps)
        return ppPhysicalHeaps[aiIndex - iNumHeaps];
    return 0;
}

bool MemoryManager::GetHeapStats(unsigned int auiIndex, bool abFullBlockInfo, HeapStats *apStats) const {
    if (auiIndex < iNumHeaps) {
        if (ppHeaps[auiIndex]) {
            ppHeaps[auiIndex]->GetHeapStats(apStats, abFullBlockInfo);
            return true;
        }
        return false;
    }
    if (auiIndex - iNumHeaps < iNumPhysicalHeaps && ppPhysicalHeaps[auiIndex - iNumHeaps]) {
        ppPhysicalHeaps[auiIndex - iNumHeaps]->GetHeapStats(apStats, abFullBlockInfo);
        return true;
    }
    return false;
}

bool MemoryManager::GetDefaultHeapStats(unsigned int auiDefaultHeapIndex, bool abFullBlockInfo, HeapStats *apStats) const {
    if (auiDefaultHeapIndex < iNumHeaps) {
        if (ppHeaps[auiDefaultHeapIndex]) {
            ppHeaps[auiDefaultHeapIndex]->GetHeapStats(apStats, abFullBlockInfo);
            return true;
        }
        return false;
    }
    if (auiDefaultHeapIndex - iNumHeaps < iNumPhysicalHeaps && ppPhysicalHeaps[auiDefaultHeapIndex - iNumHeaps]) {
        ppPhysicalHeaps[auiDefaultHeapIndex - iNumHeaps]->GetHeapStats(apStats, abFullBlockInfo);
        return true;
    }
    return false;
}

bool MemoryManager::QPoolExists(unsigned int auiPoolIndex) const {
    return pSmallBlockAllocator && auiPoolIndex < pSmallBlockAllocator->QTotalPools();
}

bool MemoryManager::GetPoolStats(unsigned int auiPoolIndex, MemoryPoolStats *apStats) const {
    if (pSmallBlockAllocator)
        return pSmallBlockAllocator->GetPoolStats(apStats, auiPoolIndex);
    return false;
}

void MemoryManager::GetPoolStoreStats(MemoryStats *apStats) {
    if (pSmallBlockAllocator)
        pSmallBlockAllocator->GetMemoryStats(apStats);
}

bool MemoryManager::GetPoolStats(unsigned int auiPoolIndex, MemoryPoolStats *apStats,
                                 unsigned int &aruiMaxConsecutiveFailedAllocCount) const {
    if (pSmallBlockAllocator)
        return pSmallBlockAllocator->GetPoolStats(apStats, auiPoolIndex);
    return false;
}

bool MemoryManager::GetPoolContextInfo(unsigned int auiPoolIndex, unsigned int *apInfoDest) const {
    memset(apInfoDest, 0, 508);
    return false;
}

int MemoryManager::OutputDebugInfo(IMemoryManagerFile *apFile, bool abOutputWalk) {
    return 0;
}

bool MemoryManager::QRunningProcessMemoryProblem() {
    return uiinPMPCount != 0;
}

unsigned int MemoryManager::GetMemoryInThreadStacks() {
    return 0;
}

void MemoryManager::SetReallocOnCrossPageBoundary(bool abReallocOnCrossPageBoundary, unsigned int auiReallocOnCrossPageBoundaryPadding) {
    ThreadLocalSettings::bReallocOnCrossPageBoundaryST = abReallocOnCrossPageBoundary;
    ThreadLocalSettings::uiReallocOnCrossPageBoundaryPaddingST = auiReallocOnCrossPageBoundaryPadding;
}

bool MemoryManager::EnableFailedAlloc(bool abEnable) {
    bool bEnableFailedAllocST = ThreadLocalSettings::bEnableFailedAllocST;
    ThreadLocalSettings::bEnableFailedAllocST = abEnable;
    return bEnableFailedAllocST;
}

#ifdef BETAVERSION
void MemoryManager::SetHeapThreadTrackOverRideEnableAndMode(MemoryManager::ThreadTrackOverRideMode aeMode) {
    ThreadLocalSettings::ThreadHeapTrackOverRideMode = aeMode;
}

void MemoryManager::SetPoolThreadTrackOverRideEnableAndMode(MemoryManager::ThreadTrackOverRideMode aeMode) {
    ThreadLocalSettings::ThreadPoolTrackOverRideMode = aeMode;
}
#endif
