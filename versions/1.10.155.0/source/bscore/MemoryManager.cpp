#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/compactingstore.h"
#include "bscore/compactingstorecommon.h"
#include "bscore/imemoryheap.h"
#include "bscore/imemorymanagerfile.h"
#include "bscore/imemorystore.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/memorymanager.local.h"
#include "bscore/memoryreportingstructs.h"
#include "bscore/scrapheap.h"
#ifdef BETAVERSION
#include "bscore/memoryusagetracker.h"
#include "bscore/nullmemorytracker.h"
#endif

namespace ThreadLocalSettings { extern bool bAllowCleanCompactingStoreST; }
namespace { extern void *pZeroAddress; }
extern char zeroReturns[32];
#undef BS_FILE
#define BS_FILE "MemoryManager.cpp"
namespace { extern __declspec(thread) unsigned int uiinPMPCount; }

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

void *MemoryManager::Reallocate(void *apOldMem, unsigned __int64 auiNewSize, unsigned int auiAlignment, bool abAlignmentRequired) {
    void *pnewMem = 0;
    if (auiNewSize) {
        pnewMem = Allocate(auiNewSize, auiAlignment, abAlignmentRequired);
        if (apOldMem) {
            if (pnewMem) {
                unsigned __int64 uioldSize = Size(apOldMem);
                BSmemcpy(pnewMem, auiNewSize, apOldMem, BSMIN(uioldSize, auiNewSize));
            }
            Deallocate(apOldMem, abAlignmentRequired);
        }
    }
    return pnewMem;
}

bool MemoryManager::AllocateCompactable(CompactingStore::HandleType &arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment,
    CompactingStore::MoveCallback *apCallback, bool abMustSucceed, bool abCompactBeforeExtend) {
    bool bresult = false;
    if (pCompactingStore) {
        unsigned int imemoryPass = 0;
        bool b = false;
        bool bdomemoryProblem = false;
        while (!(bresult = pCompactingStore->AllocateAlign(0, false, arResult, static_cast<unsigned int>(auiSize),
            static_cast<unsigned int>(auiAlignment), apCallback, abMustSucceed, abCompactBeforeExtend)) && abMustSucceed) {
            if (bdomemoryProblem) {
                ThreadLocalSettings::bAllowCleanCompactingStoreST = false;
                pCompactingStore->FlushBatchDeallocates();
                imemoryPass = ProcessMemoryProblem(pHeapsByContextA[2], imemoryPass, &b, auiSize);
                ThreadLocalSettings::bAllowCleanCompactingStoreST = true;
            } else {
                if (pSmallBlockAllocator)
                    pSmallBlockAllocator->RequestDecommit();
                pCompactingStore->FlushBatchDeallocates();
                pCompactingStore->RequestCompactForSize(auiSize + auiAlignment);
                bdomemoryProblem = abCompactBeforeExtend;
                abCompactBeforeExtend = true;
            }
        }
    }
    return bresult;
}

void MemoryManager::DeallocateCompactable(CompactingStore::HandleType &arHandle) {
    if (pCompactingStore)
        pCompactingStore->Deallocate(0, false, arHandle);
}

void MemoryManager::BeginBatchDeallocateCompactable(CompactingStore::BatchDeallocateOperation &arBatch) {
    if (pCompactingStore)
        pCompactingStore->BeginBatchDeallocate(0, false, arBatch);
}

#ifdef BETAVERSION
bool MemoryManager::IsCompactableLocked(const CompactingStore::HandleType &arHandle) const {
    return pCompactingStore && pCompactingStore->IsHandleLocked(arHandle);
}
#endif

void *MemoryManager::AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment) {
    void *presult = 0;
    unsigned int imemoryPass = 0;
    if (pCompactingStore) {
        bool ballowSystemAlloc = false;
        presult = pCompactingStore->AllocateAlignPinned(0, false, static_cast<unsigned int>(auiSize),
            static_cast<unsigned int>(auiAlignment));
        while (!presult) {
            imemoryPass = ProcessMemoryProblem(pHeapsByContextA[2], imemoryPass, &ballowSystemAlloc, auiSize);
            presult = pCompactingStore->AllocateAlignPinned(0, false, static_cast<unsigned int>(auiSize),
                static_cast<unsigned int>(auiAlignment));
        }
    }
    return presult;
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

bool MemoryManager::QDelayedFreeEnabled() {
    return (iDelayFreeBlocksEnabled > 0) ? true : false;
}

bool MemoryManager::QCheckMemOnFree() {
    return bCheckFreeBlocksOnFree;
}
#endif

IMemoryHeap *MemoryManager::GetHeapForPointer(const void *apMem) const {
    IMemoryHeap *presult = 0;
    for (unsigned short i = 0; i < iNumHeaps && !presult; ++i) {
        IMemoryHeap *pm = ppHeaps[i];
        if (pm->PointerInHeap(apMem))
            presult = pm;
    }
    return presult;
}

IMemoryHeap *MemoryManager::GetHeapForPhysicalPointer(const void *apMem) const {
    IMemoryHeap *pheap = 0;
    for (unsigned short i = 0; i < iNumPhysicalHeaps; ++i) {
        if (pheap)
            break;
        if (ppPhysicalHeaps[i]->PointerInHeap(apMem))
            pheap = ppPhysicalHeaps[i];
    }
    return pheap;
}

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

bool MemoryManager::GetPhysicalHeapStats(unsigned int auiPhysicalHeapIndex, bool abFullBlockInfo, HeapStats *apStats) const {
    unsigned int base = iNumHeaps;
    unsigned int slot = base + auiPhysicalHeapIndex;
    IMemoryHeap *pheap;
    if (slot < base) {
        pheap = ppHeaps[slot];
    } else {
        slot -= base;
        if (slot >= iNumPhysicalHeaps)
            return false;
        pheap = ppPhysicalHeaps[slot];
    }
    if (pheap) {
        pheap->GetHeapStats(apStats, abFullBlockInfo);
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

bool MemoryManager::GetCompactingStoreHeapStats(bool abFullBlockInfo, HeapStats *apStats) const {
    CompactingStore::Store *session = pCompactingStore;
    bool bresult = session ? true : false;
    if (bresult)
        session->GetHeapStats(apStats, abFullBlockInfo);
    return bresult;
}

bool MemoryManager::GetCompactingStoreMemoryStats(MemoryStats *apStats) const {
    CompactingStore::Store *session = pCompactingStore;
    bool bresult = session != 0;
    if (bresult)
        session->GetMemoryStats(apStats);
    else
        apStats->pName = 0;
    return bresult;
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
