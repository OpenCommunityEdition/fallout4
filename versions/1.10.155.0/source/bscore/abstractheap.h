#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/imemoryheap.h"
#include "bscore/memorydefs.h"

class HeapBlock;
class HeapBlockFreeHead;
struct HeapStats;
struct MemoryStats;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;

class AbstractHeap : public IMemoryHeap {
public:
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
protected:
    virtual void * DoHeapAllocation(unsigned __int64, unsigned __int64) = 0;
    virtual void DoHeapFree(void *) = 0;
    virtual unsigned __int64 CreateMorePages(void *, unsigned __int64, unsigned __int64);
    virtual unsigned __int64 CleanExtraPages(void *, unsigned __int64, unsigned __int64);
    virtual void DecommitPages(HeapBlock *);
    virtual void CommitPages(HeapBlock *, unsigned int);
public:
    AbstractHeap(unsigned __int64 aiSize, unsigned __int64 aiInitialSize, const char * apName, unsigned int aiPageSize, bool abSupportsSwapping, bool abAllowDecommits);
    virtual ~AbstractHeap();
    virtual const char * GetName() const;
    virtual void * Allocate(unsigned __int64, unsigned int) = 0;
    virtual void Deallocate(void *, unsigned int) = 0;
    virtual bool PointerInHeap(const void * apPointer) const;
    virtual void GetHeapStats(HeapStats * apStats, bool abFullBlockInfo);
    virtual void GetMemoryStats(MemoryStats * apStats);
    virtual bool ShouldTrySmallBlockPools(unsigned __int64 auiSize, MEM_CONTEXT aeContext);
#ifdef BETAVERSION
    virtual void CheckHeapIntegrity();
    virtual int OutputBucketInfo(IMemoryManagerFile *apFile);
    virtual int OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk);
    virtual void WalkBlocks(IMemoryStoreBase::IBlockWalker &arWalker);
    virtual void SetBlockAllocContext(const void *apBlock, MEM_CONTEXT aeContext);
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &areContext) const;
    virtual void SetBlockAllocCheckPoint(const void *apBlock, unsigned int auiCheckPoint);
    virtual unsigned int GetBlockAllocCheckPoint(const void *apBlock) const;
    virtual void SetBlockAllocStackTrace(const void *apBlock, unsigned int auiStackTrace);
    virtual unsigned int GetBlockAllocStackTrace(const void *apBlock) const;
#endif
    virtual unsigned __int64 TotalSize(const void *) const = 0;
    virtual unsigned int GetPageSize() const;
protected:
    void InitHeap();
    void DeleteHeap();
    void * BaseAllocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment, bool abSplitAndCommit);
    void BaseFree(void * apPointer);
    void MergeFreeBlocks(HeapBlock * apFree1, HeapBlock * apFree2);
    void TryAndDefragment(HeapBlock * apNewFree);
    void CleanEnd();
    void AddBlockToList(HeapBlock * apNewBlock);
    void AddBlockToFreeList(HeapBlock * apBlock);
    void RemoveBlockFromFreeList(HeapBlock * apBlock);
    static unsigned __int64 GetSmallFreeListForSize(unsigned __int64 auiSize) {
        return (auiSize + 15 >> 4 > 1 ? auiSize + 15 >> 4 : 1) - 1;
    }
    static unsigned __int64 GetLargeFreeTreeForSize(unsigned __int64 auiSize);
    virtual void * AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void * TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
public:
    static const int MIN_MEM_SIZE;
protected:
    static const unsigned int SMALL_FREE_TABLE_SIZE;
    static const unsigned int LARGE_FREE_TABLE_SIZE;
    BSCriticalSection CriticalSectionO;  // 0x8
    const char * pName;  // 0x30
    unsigned __int64 MinFreeBlockSize;  // 0x38
    unsigned int iPageSize;  // 0x40
    unsigned int iPageSizeFlag;  // 0x44
    unsigned __int64 MemHeapSize;  // 0x48
    unsigned __int64 iInitialSize;  // 0x50
    unsigned __int64 iCurrentSize;  // 0x58
    unsigned __int64 iWastedMemory;  // 0x60
    unsigned __int64 iMemAllocated;  // 0x68
    unsigned __int64 iMemAllocatedHigh;  // 0x70
    unsigned __int64 iBlockMemAllocated;  // 0x78
    char * pMemHeap;  // 0x80
    int iNumBlocks;  // 0x88
    HeapBlock * pBlockHead;  // 0x90
    HeapBlock * pBlockTail;  // 0x98
    int iNumFreeBlocks;  // 0xa0
#ifdef BETAVERSION
    bool bEnablePool;
#endif
    bool bAllowDecommits;  // 0xa4
    bool bSupportsSwapping;  // 0xa5
    HeapBlock * SmallFreeListsA[32];  // 0xa8
    HeapBlockFreeHead * LargeFreeTreeA[32];  // 0x1a8
#ifdef BETAVERSION
public:
    void CheckBlockList();
    void TogglePoolAllocations();
protected:
    void RecursiveCheckFreeTree(HeapBlockFreeHead *apNode);
    void CheckFreeBlock(HeapBlock *apBlock);
#endif
};
