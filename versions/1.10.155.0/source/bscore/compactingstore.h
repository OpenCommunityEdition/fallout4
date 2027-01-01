#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstobjectarena.h"
#include "bscore/compactingstorecommon.h"
#include "bscore/imemorystore.h"
#ifdef BETAVERSION
class IMemoryManagerFile;
class IMemoryStoreBase;
#endif

class IMemoryTracker;
struct BSTObjectArenaScrapAlloc;
struct HeapStats;
struct MemoryStats;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;
namespace CompactingStore { class Accessor; class BatchDeallocateOperation; class HandleType; class MoveCallback; class Store; struct AllocatedBlock; struct BlockHeader; struct FreeBlock; struct StoreBlock; }

namespace CompactingStore {

class MoveCallback {
public:
    virtual void operator()(void *, const void *, unsigned __int64) = 0;
    virtual ~MoveCallback();
};

class Accessor {
public:
    Accessor(const CompactingStore::HandleType & aRhs);
    Accessor(CompactingStore::Accessor & aRhs);
    Accessor(CompactingStore::StoreBlock * aRhs);
    Accessor();
    ~Accessor();
    CompactingStore::Accessor & operator=(const CompactingStore::HandleType & aRhs);
    CompactingStore::Accessor & operator=(CompactingStore::Accessor & aRhs);
    void Replicate(CompactingStore::Accessor & arDest) const;
    unsigned int QAccessorCount() const;
    bool operator==(const CompactingStore::Accessor & aRhs) const { return pStoreBlock == aRhs.pStoreBlock; }
    bool operator!=(const CompactingStore::Accessor & aRhs) const { return pStoreBlock != aRhs.pStoreBlock; }
    operator void *() const { return pAddress; }
private:
    static void * BeginStoreBlockAccess(volatile CompactingStore::StoreBlock * apStoreBlock);
    static void EndStoreBlockAccess(volatile CompactingStore::StoreBlock * apStoreBlock);
    CompactingStore::StoreBlock * pStoreBlock;  // 0x0
    void * pAddress;  // 0x8
};

class Store : public IMemoryStoreBase {
public:
    typedef BSNonReentrantSpinLock LockType;
    typedef BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> AutoLockType;
private:
    Store(const CompactingStore::Store &);
    Store();
public:
    Store(unsigned __int64 auiSize, unsigned __int64 auiPrecommit);
    virtual ~Store();
    bool AllocateAlign(IMemoryTracker * apTrack, bool abTrack, CompactingStore::HandleType & arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment, CompactingStore::MoveCallback * apCallback, bool abMustSucceed, bool abAllowExtend);
    void Deallocate(IMemoryTracker * apTrack, bool abTrack, CompactingStore::HandleType & arHandle);
    void BeginBatchDeallocate(IMemoryTracker * apTrack, bool abTrack, CompactingStore::BatchDeallocateOperation & arBatch);
    void FlushBatchDeallocates();
    void * AllocateAlignPinned(IMemoryTracker * apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    void DeallocatePinned(IMemoryTracker * apTrack, bool abTrack, void * apPtr);
    void RequestDecommit(bool abAlwaysCompact);
    void RequestFullCompact();
    void RequestCompactForSize(unsigned __int64 auiSize);
    void RequestStepMerge();
    bool QAddressInStore(const void * apPtr) const { return apPtr >= pAllocBase && apPtr <= pAllocEnd; }
    unsigned __int64 QSizePinned(const void * apPtr) const;
    virtual unsigned __int64 Size(const void * apBlock) const;
    virtual void GetMemoryStats(MemoryStats * apStats);
    void GetHeapStats(HeapStats * apStats, bool abFullBlockInfo);
private:
    const CompactingStore::Store & operator=(const CompactingStore::Store &);
    virtual bool ContainsBlockImpl(const void * apBlock) const;
    unsigned __int64 RequestCompact(unsigned __int64 auiAmount);
    void TryDecommit();
    CompactingStore::StoreBlock * NewStoreBlock();
    CompactingStore::FreeBlock * AddPages(unsigned __int64 auiAmount);
    void DeallocateBlock(IMemoryTracker * apTrack, bool abTrack, CompactingStore::StoreBlock * apStoreBlock);
    void RemoveFreeBlock(CompactingStore::BlockHeader * apFreeBlock, unsigned __int64 auiSize);
    void InsertFreeBlock(CompactingStore::BlockHeader * apFreeBlock, unsigned __int64 auiSize);
    void ProcessBatchDeallocate(CompactingStore::BatchDeallocateOperation & arBatch);
    void EndBatchDeallocate(CompactingStore::BatchDeallocateOperation & arBatch);
    unsigned int QListIndexForSize(unsigned __int64 auiSize) const;
    CompactingStore::FreeBlock * GetBestScoredBlockFromList(CompactingStore::FreeBlock * apList, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiAlignPadMask, unsigned int auiAlignMask, unsigned __int64 & aruiResultAddr, unsigned __int64 & aruiEndAddr, unsigned __int64 & aruiTrailerAddr, unsigned __int64 & aruiLeaderSize, unsigned __int64 & aruiBlockToUseSize);
    unsigned __int64 MergeFrom(CompactingStore::FreeBlock * apFreeBlock);
    unsigned __int64 PushFree(CompactingStore::FreeBlock *& arpFreeBlock, bool abAllowAlignPad);
    unsigned __int64 UpdateFree(CompactingStore::FreeBlock *& arpFreeBlock);
    CompactingStore::BlockHeader * MergeBlockList(CompactingStore::FreeBlock *& arpList, CompactingStore::BlockHeader * apLowestBlock);
    bool QStoreBlockInStore(const CompactingStore::StoreBlock * apBlock) const;
    bool QFreeBlockIsValid(const CompactingStore::FreeBlock * apFreeBlock) const;
    bool QAllocatedBlockIsValid(const CompactingStore::AllocatedBlock * apAllocatedBlock) const;
    bool QBlockIsValid(const CompactingStore::BlockHeader * apBlock) const;
    bool QNextBlockIsValid(const CompactingStore::BlockHeader * apBlock) const;
    bool QLastBlockIsValid() const;
    void ValidateBlocks() const;
    BSNonReentrantSpinLock Lock;  // 0x8
    void * pAllocBase;  // 0x10
    void * pAllocEndMin;  // 0x18
    void * pAllocEnd;  // 0x20
    void * pStoreEnd;  // 0x28
    CompactingStore::BlockHeader * pLastBlock;  // 0x30
    CompactingStore::FreeBlock * pSmallFreeA[66];  // 0x38
    CompactingStore::FreeBlock * pCurrentFree;  // 0x248
    CompactingStore::FreeBlock * pNextMerge;  // 0x250
    CompactingStore::StoreBlock * pStoreBlockMin;  // 0x258
    CompactingStore::StoreBlock * pNextStoreBlock;  // 0x260
    CompactingStore::StoreBlock * pFreeStoreBlockList;  // 0x268
    unsigned int CurrentThread;  // 0x270
    unsigned __int64 uiAllocated;  // 0x278
    unsigned int uiNumAllocatedBlocks;  // 0x280
    unsigned __int64 uiFree;  // 0x288
    unsigned int uiNumFreeBlocks;  // 0x290
    unsigned int uiCompacted;  // 0x294
    unsigned int uiBatchDeallocateTlsSlot;  // 0x298
#ifdef BETAVERSION
public:
    bool IsHandleLocked(const CompactingStore::HandleType &arHandle) const;
    virtual void WalkBlocks(IMemoryStoreBase::IBlockWalker &arBlockWalker);
    int OutputBucketInfo(IMemoryManagerFile *apFile);
    int OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk);
    virtual void SetBlockAllocContext(const void *apBlock, MEM_CONTEXT aeContext);
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &arContext) const;
    virtual void SetBlockAllocCheckPoint(const void *apBlock, unsigned int auiCheckPoint);
    virtual unsigned int GetBlockAllocCheckPoint(const void *apBlock) const;
    virtual void SetBlockAllocStackTrace(const void *apBlock, unsigned int auiCallStackRecord);
    virtual unsigned int GetBlockAllocStackTrace(const void *apBlock) const;
#endif
};

class BatchDeallocateOperation {
public:
    BatchDeallocateOperation();
    ~BatchDeallocateOperation();
private:
    BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32> HandleArena;  // 0x0
    CompactingStore::Store * pStore;  // 0x40
    IMemoryTracker * pTrack;  // 0x48
    bool bTrack;  // 0x50
};

}  // namespace CompactingStore
