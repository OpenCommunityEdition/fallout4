#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/imemoryheap.h"
#include "bscore/memorydefs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class HeapBlock;
class HeapBlockFreeHead;
struct HeapStats;
struct MemoryStats;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap {
public:
    struct FreeBlock {
        FreeBlock *pNext;
    };
    struct BlockPage {
        FreeBlock *PopBlock();
        void PushBlock(FreeBlock *apBlock);
        BlockPage *pLeft;
        BlockPage *pRight;
        FreeBlock *pBlocks;
        unsigned short usTotalElem;
        unsigned short usFreeElem;
    };
    struct MegaBlockPage {
        char Mem[2088960];
        BlockPage BlockPageA[255];
        MegaBlockPage *pLeft;
        MegaBlockPage *pRight;
        BlockPage *pFreeBlockPages;
        unsigned short uiFreeBlockPages;
        unsigned short NextBlockPageAlloc;
        bool bDecommitted;
    };
    struct Row {
        void RemoveFullPage(BlockPage *apPage);
        void AddPage(BlockPage *apPage, int aiBufferSize, char *apBuffer);
        void RemovePage(BlockPage *apPage);
        void InsertEmptyPage(BlockPage *apPage);
        void InsertNonEmptyPage(BlockPage *apPage);
        BlockPage *pPageList;
        BlockPage *pCurrAlloc;
        int iTotalFreeBlocks;
        int iTotalAllocatedBlocks;
        int iTotalBytes;
        int iElemSize;
    };
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
    bhkThreadMemorySource(int aiAddressSpaceSize);
    virtual ~bhkThreadMemorySource();
    virtual void *blockAlloc(int ainBytes);
    virtual void blockFree(void *apPtr, int ainBytes);
    virtual void *bufAlloc(int &aiReqNumBytesInOut);
    virtual void bufFree(void *apPtr, int aiNumBytes);
    virtual void *bufRealloc(void *pold, int oldNumBytes, int &reqNumBytesInOut);
    virtual void blockAllocBatch(void **apPtrsOut, int aiNumPtrs, int aiBlockSize);
    virtual void blockFreeBatch(void **apPtrsIn, int aiNumPtrs, int aiBlockSize);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *apPtr, int ainBytes) const;
    void AttemptMergeAndDecommit();
    virtual const char *GetName() const;
    virtual unsigned int GetPageSize() const;
    virtual unsigned __int64 Size(const void *apPointer) const;
    virtual void GetMemoryStats(MemoryStats *apStats);
    virtual void *Allocate(unsigned __int64, unsigned int);
    virtual void Deallocate(void *, unsigned int);
    virtual bool PointerInHeap(const void *apPointer) const;
    virtual unsigned __int64 TotalSize(const void *apPointer) const;
    virtual void GetHeapStats(HeapStats *apStats, bool abFullBlockInfo);
    virtual bool ShouldTrySmallBlockPools(unsigned __int64, MEM_CONTEXT);
#ifdef BETAVERSION
    virtual void WalkBlocks(IMemoryStoreBase::IBlockWalker &arBlockWalker);
    virtual int OutputBucketInfo(IMemoryManagerFile *apFile);
    virtual int OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk);
    virtual void CheckHeapIntegrity();
    virtual void SetBlockAllocContext(const void *apBlock, MEM_CONTEXT aeContext);
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &arContext) const;
    virtual void SetBlockAllocCheckPoint(const void *apBlock, unsigned int auiCheckPoint);
    virtual unsigned int GetBlockAllocCheckPoint(const void *apBlock) const;
    virtual void SetBlockAllocStackTrace(const void *apBlock, unsigned int auiCallStackRecord);
    virtual unsigned int GetBlockAllocStackTrace(const void *apBlock) const;
    static bhkThreadMemorySource *spDebuggingInstance;
#endif
private:
    bool QPtrInSource(const void *apPtr) const;
    bool QPtrInRows(const void *apPtr) const;
    void ConstructTables();
    HeapBlock *RequestHeapBlock(int ainBytes);
    bool TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin);
    HeapBlock *ExtendUsedSpace(unsigned __int64 ainBytes);
    void *PrepareBlockForUse(HeapBlock *apBlock, int &arOutBytes);
    void *BaseNonRowBlockAllocate(unsigned __int64 ainBytes, int &arOutBytes);
    void *BaseRowBlockAllocate(Row &arRow, int &arOutBytes, bool abAddPages);
    void *BaseBlockAllocate(unsigned __int64 ainBytes, int &arOutBytes);
    void *BaseAllocate(unsigned __int64 ainBytes, int &arOutBytes);
    void BaseNonRowBlockFree(void *apPtr);
    void BaseRowBlockFree(Row &arRow, void *apPtr);
    void BaseBlockFree(void *apPtr, unsigned __int64 ainBytes);
    void BaseFree(void *apPtr, unsigned __int64 ainBytes);
    void AddFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
    void RemoveFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
    HeapBlock *MergeBlocksAdjacentTo(HeapBlock *apBlock);
    void MergeBlocksAdjacentToUpwards(HeapBlock *apBlock);
    void CleanEndBlocks();
    void DecommitPages(HeapBlock *apBlock);
    bool TryCommitPages(HeapBlock *apBlock);
    static int QSmallRowIndexForSize(unsigned __int64 aiSize);
    static int QLargeRowIndexForSize(unsigned __int64 aiSize);
    static int QLargeFreeTreeForSize(unsigned __int64 aiSize);
    BlockPage *AllocBlockPage(char *&arpOutBuffer, bool abAddPages);
    void FreeBlockPage(BlockPage *apPage, MegaBlockPage *apOwner);
    void FreeBlockPage(BlockPage *apPage);
    void ClearFullPages(Row *apRow);
    MegaBlockPage *AddrToMegaBlockPage(const void *apPtr) const;
    BSCriticalSection Lock;
    Row *pRowA;
    unsigned short *pSmallRowIndexA;
    unsigned short *pLargeRowIndexA;
    HeapBlock **pListA;
    HeapBlockFreeHead **pLargeFreeTreeA;
    HeapBlock *pFirstBlock;
    HeapBlock *pLastBlock;
    void *pMemoryRoot;
    char *pAllocBase;
    char *pBlockStart;
    char *pAllocEnd;
    char *pCommitEnd;
    char *pBlockPageCommit;
    char *pAddressSpaceEnd;
    MegaBlockPage *pMegaBlockPageList;
    MegaBlockPage *pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
#ifdef BETAVERSION
public:
    static void KillSDM();
    void TrackAllocation(void *apAllocation, unsigned __int64 aulSize);
    void TrackDeallocation(void *apDeallocation, unsigned __int64 aulSize);
#endif
};
