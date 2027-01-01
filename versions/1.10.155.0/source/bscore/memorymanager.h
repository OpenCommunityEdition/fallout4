#pragma once
#include "bscore/scrapheap.h"

class BSSmallBlockAllocator;
class IMemoryHeap;
class IMemoryManagerFile;
class IMemoryTracker;
class MemoryManager;
class MemoryPoolStats;
struct HeapStats;
struct MemoryStats;
template <class T> class BSTEventSink;
namespace CompactingStore { class BatchDeallocateOperation; class HandleType; class MoveCallback; class Store; }
namespace MemoryManagement { struct PMPEvent; }

namespace MemoryManagement {

struct PMPEvent {
    enum Stage {
        Started,
        Finished,
    };
    PMPEvent(MemoryManagement::PMPEvent::Stage aeStage) : eStage(aeStage) {}
    MemoryManagement::PMPEvent::Stage eStage;
};

void RegisterSink(BSTEventSink<PMPEvent> *apSink);

}  // namespace MemoryManagement

#ifdef BETAVERSION
class MemoryUsageTracker;

// What the threads allocate memory for, and the check points of each context.
class MemoryContextTracker {
public:
    MemoryContextTracker();
    unsigned int GetThreadIndexByThreadID(unsigned int auiThreadID);
    unsigned int GetCurrentThreadIndex();
    void SetMemContext(MEM_CONTEXT aeContext);
    void SetMemContextByThreadIndex(unsigned int auiThreadIndex, MEM_CONTEXT aeContext) {
        if (auiThreadIndex < uiMAX_THREADS)
            iMemContextA[auiThreadIndex] = aeContext;
    }
    MEM_CONTEXT GetMemContext();
    MEM_CONTEXT GetMemContextByThreadIndex(unsigned int auiThreadIndex) {
        return auiThreadIndex < uiMAX_THREADS ? iMemContextA[auiThreadIndex] : MC_CORE_UNKNOWN;
    }
    bool IsMemContextChangable();
    bool IsMemContextChangableByThreadIndex(unsigned int auiThreadIndex);
    void SetMemContextChangable(bool abChangable);
    void SetMemContextChangableByThreadIndex(unsigned int auiThreadIndex, bool abChangable);
    void SetCheckPoint(unsigned int auiCheckPoint, MEM_CONTEXT aeContext);
    unsigned int GetCheckPoint();
    unsigned int GetCheckPoint(MEM_CONTEXT aeContext) const;
    void SetStackTraceEnabled(bool abEnabled, MEM_CONTEXT aeContext);
    bool GetStackTraceEnabled();
    bool GetStackTraceEnabled(MEM_CONTEXT aeContext) const;

private:
    void Initialize();

public:
    static const unsigned int uiMAX_THREADS = 96;

private:
    MEM_CONTEXT iMemContextA[96];
    bool bMemContextChangableA[96];
    unsigned int uiCurrentCheckPointA[126];
    bool bStackTraceEnabledA[126];
};

namespace MemoryManagement {
struct TrackExternalStoreEntry;
}
#endif

class MemoryManager {
public:
    struct ThreadScrapHeap {
        ThreadScrapHeap();
        static const unsigned __int64 MinCommit;
        ScrapHeap Heap;
        MemoryManager::ThreadScrapHeap *pNext;
        unsigned int OwningThread;
    };
    struct AutoScrapBuffer {
    private:
        AutoScrapBuffer(const MemoryManager::AutoScrapBuffer &amBuffer);
    public:
        AutoScrapBuffer(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
        AutoScrapBuffer(MemoryManager::AutoScrapBuffer &&amBuffer) : pPtr(amBuffer.pPtr) { amBuffer.pPtr = nullptr; }
        AutoScrapBuffer();
    private:
        MemoryManager::AutoScrapBuffer &operator=(const MemoryManager::AutoScrapBuffer &amBuffer);
    public:
        MemoryManager::AutoScrapBuffer &operator=(MemoryManager::AutoScrapBuffer &&amBuffer) {
            Swap(amBuffer);
            return *this;
        }
        ~AutoScrapBuffer();
        void *QPtr() const { return pPtr; }
        void Swap(MemoryManager::AutoScrapBuffer &arOther) {
            void *pOther = arOther.pPtr;
            arOther.pPtr = pPtr;
            pPtr = pOther;
        }
    private:
        void *pPtr;
    };
    struct AutoEnableFailedAlloc {
        AutoEnableFailedAlloc() { bPrev = MemoryManager::EnableFailedAlloc(true); }
        ~AutoEnableFailedAlloc() { MemoryManager::EnableFailedAlloc(bPrev); }
    private:
        bool bPrev;
    };
    ~MemoryManager();
    void RegisterSink(BSTEventSink<MemoryManagement::PMPEvent> *apSink) { MemoryManagement::RegisterSink(apSink); }
    void UnregisterSink(BSTEventSink<MemoryManagement::PMPEvent> *);
    static MemoryManager &Instance();
#ifdef BETAVERSION
    MemoryContextTracker &GetContextTracker() { return kContextTracker; }
#endif
protected:
    void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
public:
    void *Allocate(unsigned __int64 auiSize) { return Allocate(auiSize, 0, false); }
    void *AllocateAligned(unsigned __int64 auiSize, unsigned int auiAlignment) { return Allocate(auiSize, auiAlignment, true); }
    void *AllocatePhysical(unsigned __int64, unsigned long);
    bool AllocateCompactable(CompactingStore::HandleType &arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment, CompactingStore::MoveCallback *apCallback, bool abMustSucceed, bool abCompactBeforeExtend);
    void DeallocateCompactable(CompactingStore::HandleType &arHandle);
    void BeginBatchDeallocateCompactable(CompactingStore::BatchDeallocateOperation &arBatch);
    void *AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    void DeallocateCompactablePinned(void *apPtr);
    void *TryAndAllocate(unsigned __int64);
protected:
    void *Reallocate(void *apOldMem, unsigned __int64 auiNewSize, unsigned int auiAlignment, bool abAlignmentRequired);
public:
    void *Reallocate(void *apMem, unsigned __int64 auiSize) { return Reallocate(apMem, auiSize, 0, false); }
    void *ReallocateAligned(void *apMem, unsigned __int64 auiSize, unsigned int auiAlignment) {
        return Reallocate(apMem, auiSize, auiAlignment, true);
    }
protected:
    void Deallocate(void *apMem, bool abAlignmentRequired);
public:
    void Deallocate(void *apMem) { Deallocate(apMem, false); }
    void DeallocateAligned(void *apMem) { Deallocate(apMem, true); }
    void DeallocatePhysical(void *, unsigned long, unsigned long);
    void SetExternalHavokAllocator(IMemoryHeap *apAllocator);
    void GetExternalHavokAllocatorStats(MemoryStats *apStats) const;
    IMemoryHeap *QExternalHavokAllocator() const;
    void CleanPools();
    void CleanCompactingStore(bool abAlwaysCompact);
    void CompactCompactingStore();
    void StepCompactingStoreMerge();
    void GetPoolStoreStats(MemoryStats *apStats);
    ScrapHeap *GetThreadScrapHeap();
    void Memset(void *, const int, unsigned __int64) const;
    void Memcpy(void *, void *, unsigned __int64) const;
    bool GetHeapStats(unsigned int auiIndex, bool abFullBlockInfo, HeapStats *apStats) const;
    bool GetPhysicalHeapStats(unsigned int auiPhysicalHeapIndex, bool abFullBlockInfo, HeapStats *apStats) const;
    bool GetDefaultHeapStats(unsigned int auiDefaultHeapIndex, bool abFullBlockInfo, HeapStats *apStats) const;
    bool GetCompactingStoreHeapStats(bool abFullBlockInfo, HeapStats *apStats) const;
    bool GetCompactingStoreMemoryStats(MemoryStats *apStats) const;
    unsigned int QTotalPools();
    bool QPoolExists(unsigned int auiPoolIndex) const;
    bool GetPoolStats(unsigned int auiPoolIndex, MemoryPoolStats *apStats, unsigned int &aruiMaxConsecutiveFailedAllocCount) const;
    bool GetPoolStats(unsigned int auiPoolIndex, MemoryPoolStats *apStats) const;
    bool GetPoolContextInfo(unsigned int auiPoolIndex, unsigned int *apInfoDest) const;
    unsigned __int64 Size(const void *apPtr) const;
    unsigned int GetNumHeaps() const { return iNumPhysicalHeaps + iNumHeaps; }
    unsigned int GetNumPhysicalHeaps() const;
    int GetCalculatedMemoryUsed();
    int GetReportedMemoryUsed();
    int OutputDebugInfo(IMemoryManagerFile *apFile, bool abOutputWalk);
    unsigned int GetMemoryInThreadStacks();
    unsigned int QSysAllocBytes();
    unsigned int QMallocBytes();
    static bool QHeapTracking() { return false; }
    static bool QPoolTracking() { return false; }
    BSSmallBlockAllocator *QSmallBlockAllocator() const { return pSmallBlockAllocator; }
    static void SetReallocOnCrossPageBoundary(bool abReallocOnCrossPageBoundary, unsigned int auiReallocOnCrossPageBoundaryPadding);
    static bool EnableFailedAlloc(bool abEnable);
    unsigned int ClearMainThreadMemoryProblemPassSignal() { return iMainThreadMemoryProblemPassSignal = 0; }
    unsigned int QMainThreadMemoryProblemPassSignal() { return iMainThreadMemoryProblemPassSignal; }
    unsigned __int64 QFailedAllocationSize();
    unsigned int QNumberOfMemoryProblemPassesRun();
    unsigned __int64 QTimeOfLastMemoryProblemPass();
    bool QInitialized() const;
    IMemoryHeap *GetHeapByIndex(unsigned int aiIndex) const;
    IMemoryHeap *GetHeapForPointer(const void *apMem) const;
    IMemoryHeap *GetHeapForPhysicalPointer(const void *apMem) const;
    static void SetAllowSizeRestrictedHeapUse(bool);
    static bool QRunningProcessMemoryProblem();
    unsigned int ProcessMemoryProblem(IMemoryHeap *, int, bool *, unsigned __int64);
#ifdef BETAVERSION
    static IMemoryTracker *&QTrackerPtr();
#else
    static IMemoryTracker *QTrackerPtr() { return nullptr; }
#endif
protected:
    void AddPool(unsigned int aiBlockSize, unsigned int aiPoolSize, char *apDesc, unsigned int aiInitialSize);
    void CreatePoolStore(unsigned int aAddressRangeSize, unsigned int aInitialCommit);
    void CreateCompactingStore(unsigned int auiSize, unsigned int auiInitialCommit);
    MemoryManager();
    void Initialize();
    void InitializeStandard();
    void RegisterMemoryManager();
    void SpecifyMemoryLayout();
    void SpecifyPools();
    unsigned int ProcessMemoryProblemImpl(IMemoryHeap *, int, bool *);
    void *DoSystemAllocation(unsigned __int64 auiSize, unsigned __int64 auiAlignment, bool abAlignmentRequired);
    void DoSystemDeallocation(void *apMem, bool abAlignmentRequired);
    static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
public:
    static const int DEFAULT_ALIGNMENT;
protected:
    static const int MIN_MEM_SIZE;
    static bool bCheckFreeBlocksOnFree;
    static unsigned int iDelayFreeBlocksEnabled;
    static bool bHeapTracking;
    static bool bPoolTracking;
    bool bInitialized;
#ifdef BETAVERSION
    MemoryUsageTracker *pUsageTracker;
    MemoryContextTracker kContextTracker;
#endif
    unsigned short iNumHeaps;
    unsigned short iNumPhysicalHeaps;
    IMemoryHeap **ppHeaps;
    bool *pAllowOtherContextAllocs;
    IMemoryHeap *pHeapsByContextA[127];
    MemoryManager::ThreadScrapHeap *pThreadScrapHeap;
    IMemoryHeap **ppPhysicalHeaps;
    IMemoryHeap *pBigAllocHeap;
    IMemoryHeap *pEmergencyHeap;
    BSSmallBlockAllocator *pSmallBlockAllocator;
    CompactingStore::Store *pCompactingStore;
    IMemoryHeap *pExternalHavokAllocator;
#ifdef BETAVERSION
    MemoryManagement::TrackExternalStoreEntry *pTrackedExternalStores;
#endif
    bool bSpecialHeaps;
    bool bAllowPoolUse;
    unsigned int iSysAllocBytes;
    unsigned int iMallocBytes;
    unsigned int iAlignmentForPools;
    unsigned int iMainThreadMemoryProblemPassSignal;
    unsigned __int64 iFailedAllocationSize;
    unsigned int iNumMemoryProblemPassesRun;
    unsigned __int64 iTimeOfLastMemoryProblemPass;
    IMemoryHeap *pDefaultHeap;
#ifdef BETAVERSION
public:
    enum ThreadTrackOverRideMode {
        TTORM_OFF,
        TTORM_TRACKING_DISABLED,
        TTORM_TRACKING_ENABLED,
        TTORM_TOTAL,
    };
    bool IsCompactableLocked(const CompactingStore::HandleType &arHandle) const;
    void ModSizeForLoadedModules();
    void WalkBlocks(IMemoryStoreBase::IBlockWalker &arBlockWalker);
    void Install(IMemoryTracker *apT);
    void Uninstall();
    bool GetBlockContext(const void *apMem, MEM_CONTEXT &arContext);
    MemoryUsageTracker *GetUsageTracker();
    void RegisterExternalTrackingEntry(MemoryManagement::TrackExternalStoreEntry *apEntry);
    void CheckMemoryIntegrity(bool);
    static void CheckDelayedFreeBlocks();
    static void EnableDelayedFree();
    static void DisableDelayedFree();
    static void SetCheckMemOnFree(bool abVal);
    static bool QDelayedFreeEnabled();
    static bool QCheckMemOnFree();
    static void SetHeapThreadTrackOverRideEnableAndMode(MemoryManager::ThreadTrackOverRideMode aeMode);
    static void SetPoolThreadTrackOverRideEnableAndMode(MemoryManager::ThreadTrackOverRideMode aeMode);
    static void SetHeapTracking(bool abheapTracking);
    static void SetPoolTracking(bool abpoolTracking);
protected:
    void InitializeStackTrace();
    int OutputModuleInfoToFile(IMemoryManagerFile *apFile);
    int OutputPoolInfoToFile(IMemoryManagerFile *apFile);
    int OutputHeapInfoToFile(IMemoryManagerFile *apFile, bool abOutputWalk);
    void InitializeTrackers();
#endif
};

inline MemoryManager &MemoryManager::Instance() {
    static unsigned int uiinitFence;
    static char cbuffer[sizeof(MemoryManager)];
    if (uiinitFence != 2)
        UpdateInitState(cbuffer, &uiinitFence);
    return *reinterpret_cast<MemoryManager *>(cbuffer);
}

#include "bscore/newoverloads.h"
#include "bscore/win32/bsmemoryutility_win32.inl"

#ifdef BETAVERSION
class IMemoryStoreBase;

namespace MemoryManagement {

struct TrackExternalStoreEntry {
    TrackExternalStoreEntry(IMemoryStoreBase *apStore);
    TrackExternalStoreEntry();
    ~TrackExternalStoreEntry();
    IMemoryStoreBase *pStore;
private:
    MemoryManagement::TrackExternalStoreEntry *pNext;
};

}  // namespace MemoryManagement
#endif
