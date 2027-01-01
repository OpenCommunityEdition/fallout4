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
    PMPEvent(MemoryManagement::PMPEvent::Stage aeStage);
    MemoryManagement::PMPEvent::Stage eStage;  // 0x0
};

}  // namespace MemoryManagement

class MemoryManager {
public:
    struct ThreadScrapHeap {
        ThreadScrapHeap();
        static const unsigned __int64 MinCommit;
        ScrapHeap Heap;  // 0x0
        MemoryManager::ThreadScrapHeap * pNext;  // 0x90
        unsigned int OwningThread;  // 0x98
    };
    struct AutoScrapBuffer {
    private:
        AutoScrapBuffer(const MemoryManager::AutoScrapBuffer & amBuffer);
    public:
        AutoScrapBuffer(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
        AutoScrapBuffer(MemoryManager::AutoScrapBuffer && amBuffer);
        AutoScrapBuffer();
    private:
        MemoryManager::AutoScrapBuffer & operator=(const MemoryManager::AutoScrapBuffer & amBuffer);
    public:
        MemoryManager::AutoScrapBuffer & operator=(MemoryManager::AutoScrapBuffer && amBuffer);
        ~AutoScrapBuffer();
        void * QPtr() const;
        void Swap(MemoryManager::AutoScrapBuffer & arOther);
    private:
        void * pPtr;  // 0x0
    };
    struct AutoEnableFailedAlloc {
        AutoEnableFailedAlloc();
        ~AutoEnableFailedAlloc();
    private:
        bool bPrev;  // 0x0
    };
    ~MemoryManager();
    void RegisterSink(BSTEventSink<MemoryManagement::PMPEvent> * apSink);
    void UnregisterSink(BSTEventSink<MemoryManagement::PMPEvent> *);
    static MemoryManager & Instance();
protected:
    void * Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
public:
    void * Allocate(unsigned __int64 auiSize);
    void * AllocateAligned(unsigned __int64 auiSize, unsigned int auiAlignment);
    void * AllocatePhysical(unsigned __int64, unsigned long);
    bool AllocateCompactable(CompactingStore::HandleType & arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment, CompactingStore::MoveCallback * apCallback, bool abMustSucceed, bool abCompactBeforeExtend);
    void DeallocateCompactable(CompactingStore::HandleType & arHandle);
    void BeginBatchDeallocateCompactable(CompactingStore::BatchDeallocateOperation & arBatch);
    void * AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    void DeallocateCompactablePinned(void * apPtr);
    void * TryAndAllocate(unsigned __int64);
protected:
    void * Reallocate(void * apOldMem, unsigned __int64 auiNewSize, unsigned int auiAlignment, bool abAlignmentRequired);
public:
    void * Reallocate(void * apMem, unsigned __int64 auiSize);
    void * ReallocateAligned(void * apMem, unsigned __int64 auiSize, unsigned int auiAlignment);
protected:
    void Deallocate(void * apMem, bool abAlignmentRequired);
public:
    void Deallocate(void * apMem);
    void DeallocateAligned(void * apMem);
    void DeallocatePhysical(void *, unsigned long, unsigned long);
    void SetExternalHavokAllocator(IMemoryHeap * apAllocator);
    void GetExternalHavokAllocatorStats(MemoryStats * apStats) const;
    IMemoryHeap * QExternalHavokAllocator() const;
    void CleanPools();
    void CleanCompactingStore(bool abAlwaysCompact);
    void CompactCompactingStore();
    void StepCompactingStoreMerge();
    void GetPoolStoreStats(MemoryStats * apStats);
    ScrapHeap * GetThreadScrapHeap();
    void Memset(void *, const int, unsigned __int64) const;
    void Memcpy(void *, void *, unsigned __int64) const;
    bool GetHeapStats(unsigned int auiIndex, bool abFullBlockInfo, HeapStats * apStats) const;
    bool GetPhysicalHeapStats(unsigned int auiPhysicalHeapIndex, bool abFullBlockInfo, HeapStats * apStats) const;
    bool GetDefaultHeapStats(unsigned int auiDefaultHeapIndex, bool abFullBlockInfo, HeapStats * apStats) const;
    bool GetCompactingStoreHeapStats(bool abFullBlockInfo, HeapStats * apStats) const;
    bool GetCompactingStoreMemoryStats(MemoryStats * apStats) const;
    unsigned int QTotalPools();
    bool QPoolExists(unsigned int auiPoolIndex) const;
    bool GetPoolStats(unsigned int auiPoolIndex, MemoryPoolStats * apStats, unsigned int & aruiMaxConsecutiveFailedAllocCount) const;
    bool GetPoolStats(unsigned int auiPoolIndex, MemoryPoolStats * apStats) const;
    bool GetPoolContextInfo(unsigned int auiPoolIndex, unsigned int * apInfoDest) const;
    unsigned __int64 Size(const void * apPtr) const;
    unsigned int GetNumHeaps() const;
    unsigned int GetNumPhysicalHeaps() const;
    int GetCalculatedMemoryUsed();
    int GetReportedMemoryUsed();
    int OutputDebugInfo(IMemoryManagerFile * apFile, bool abOutputWalk);
    unsigned int GetMemoryInThreadStacks();
    unsigned int QSysAllocBytes();
    unsigned int QMallocBytes();
    static bool QHeapTracking();
    static bool QPoolTracking();
    BSSmallBlockAllocator * QSmallBlockAllocator() const;
    static void SetReallocOnCrossPageBoundary(bool abReallocOnCrossPageBoundary, unsigned int auiReallocOnCrossPageBoundaryPadding);
    static bool EnableFailedAlloc(bool abEnable);
    unsigned int ClearMainThreadMemoryProblemPassSignal();
    unsigned int QMainThreadMemoryProblemPassSignal();
    unsigned __int64 QFailedAllocationSize();
    unsigned int QNumberOfMemoryProblemPassesRun();
    unsigned __int64 QTimeOfLastMemoryProblemPass();
    bool QInitialized() const;
    IMemoryHeap * GetHeapByIndex(unsigned int aiIndex) const;
    IMemoryHeap * GetHeapForPointer(const void * apMem) const;
    IMemoryHeap * GetHeapForPhysicalPointer(const void * apMem) const;
    static void SetAllowSizeRestrictedHeapUse(bool);
    static bool QRunningProcessMemoryProblem();
    unsigned int ProcessMemoryProblem(IMemoryHeap *, int, bool *, unsigned __int64);
    static IMemoryTracker * QTrackerPtr();
protected:
    void AddPool(unsigned int aiBlockSize, unsigned int aiPoolSize, char * apDesc, unsigned int aiInitialSize);
    void CreatePoolStore(unsigned int aAddressRangeSize, unsigned int aInitialCommit);
    void CreateCompactingStore(unsigned int auiSize, unsigned int auiInitialCommit);
    MemoryManager();
    void Initialize();
    void InitializeStandard();
    void RegisterMemoryManager();
    void SpecifyMemoryLayout();
    void SpecifyPools();
    unsigned int ProcessMemoryProblemImpl(IMemoryHeap *, int, bool *);
    void * DoSystemAllocation(unsigned __int64 auiSize, unsigned __int64 auiAlignment, bool abAlignmentRequired);
    void DoSystemDeallocation(void * apMem, bool abAlignmentRequired);
    static void UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
public:
    static const int DEFAULT_ALIGNMENT;
protected:
    static const int MIN_MEM_SIZE;
    static bool bCheckFreeBlocksOnFree;
    static unsigned int iDelayFreeBlocksEnabled;
    static bool bHeapTracking;
    static bool bPoolTracking;
    bool bInitialized;  // 0x0
    unsigned short iNumHeaps;  // 0x2
    unsigned short iNumPhysicalHeaps;  // 0x4
    IMemoryHeap ** ppHeaps;  // 0x8
    bool * pAllowOtherContextAllocs;  // 0x10
    IMemoryHeap * pHeapsByContextA[127];  // 0x18
    MemoryManager::ThreadScrapHeap * pThreadScrapHeap;  // 0x410
    IMemoryHeap ** ppPhysicalHeaps;  // 0x418
    IMemoryHeap * pBigAllocHeap;  // 0x420
    IMemoryHeap * pEmergencyHeap;  // 0x428
    BSSmallBlockAllocator * pSmallBlockAllocator;  // 0x430
    CompactingStore::Store * pCompactingStore;  // 0x438
    IMemoryHeap * pExternalHavokAllocator;  // 0x440
    bool bSpecialHeaps;  // 0x448
    bool bAllowPoolUse;  // 0x449
    unsigned int iSysAllocBytes;  // 0x44c
    unsigned int iMallocBytes;  // 0x450
    unsigned int iAlignmentForPools;  // 0x454
    unsigned int iMainThreadMemoryProblemPassSignal;  // 0x458
    unsigned __int64 iFailedAllocationSize;  // 0x460
    unsigned int iNumMemoryProblemPassesRun;  // 0x468
    unsigned __int64 iTimeOfLastMemoryProblemPass;  // 0x470
    IMemoryHeap * pDefaultHeap;  // 0x478
};
