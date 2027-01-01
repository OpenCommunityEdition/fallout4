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
    struct MegaBlockPage {
        char Mem[2088960];  // 0x0
        bhkThreadMemorySource::BlockPage BlockPageA[255];  // 0x1fe000
        bhkThreadMemorySource::MegaBlockPage * pLeft;  // 0x1fffe0
        bhkThreadMemorySource::MegaBlockPage * pRight;  // 0x1fffe8
        bhkThreadMemorySource::BlockPage * pFreeBlockPages;  // 0x1ffff0
        unsigned short uiFreeBlockPages;  // 0x1ffff8
        unsigned short NextBlockPageAlloc;  // 0x1ffffa
        bool bDecommitted;  // 0x1ffffc
    };
    struct FreeBlock {
        bhkThreadMemorySource::FreeBlock * pNext;  // 0x0
    };
    struct BlockPage {
        bhkThreadMemorySource::FreeBlock * PopBlock();
        void PushBlock(bhkThreadMemorySource::FreeBlock * apBlock);
        bhkThreadMemorySource::BlockPage * pLeft;  // 0x0
        bhkThreadMemorySource::BlockPage * pRight;  // 0x8
        bhkThreadMemorySource::FreeBlock * pBlocks;  // 0x10
        unsigned short usTotalElem;  // 0x18
        unsigned short usFreeElem;  // 0x1a
    };
    struct Row {
        void RemoveFullPage(bhkThreadMemorySource::BlockPage * apPage);
        void AddPage(bhkThreadMemorySource::BlockPage * apPage, int aiBufferSize, char * apBuffer);
        void RemovePage(bhkThreadMemorySource::BlockPage * apPage);
        void InsertEmptyPage(bhkThreadMemorySource::BlockPage * apPage);
        void InsertNonEmptyPage(bhkThreadMemorySource::BlockPage * apPage);
        bhkThreadMemorySource::BlockPage * pPageList;  // 0x0
        bhkThreadMemorySource::BlockPage * pCurrAlloc;  // 0x8
        int iTotalFreeBlocks;  // 0x10
        int iTotalAllocatedBlocks;  // 0x14
        int iTotalBytes;  // 0x18
        int iElemSize;  // 0x1c
    };
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
    bhkThreadMemorySource(int aiAddressSpaceSize);
    virtual ~bhkThreadMemorySource();
    virtual void * blockAlloc(int ainBytes);
    virtual void blockFree(void * apPtr, int ainBytes);
    virtual void * bufAlloc(int & aiReqNumBytesInOut);
    virtual void bufFree(void * apPtr, int aiNumBytes);
    virtual void * bufRealloc(void * pold, int oldNumBytes, int & reqNumBytesInOut);
    virtual void blockAllocBatch(void ** apPtrsOut, int aiNumPtrs, int aiBlockSize);
    virtual void blockFreeBatch(void ** apPtrsIn, int aiNumPtrs, int aiBlockSize);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void * apPtr, int ainBytes) const;
    void AttemptMergeAndDecommit();
    virtual const char * GetName() const;
    virtual unsigned int GetPageSize() const;
    virtual unsigned __int64 Size(const void * apPointer) const;
    virtual void GetMemoryStats(MemoryStats * apStats);
    virtual void * Allocate(unsigned __int64, unsigned int);
    virtual void Deallocate(void *, unsigned int);
    virtual bool PointerInHeap(const void * apPointer) const;
    virtual unsigned __int64 TotalSize(const void * apPointer) const;
    virtual void GetHeapStats(HeapStats * apStats, bool abFullBlockInfo);
    virtual bool ShouldTrySmallBlockPools(unsigned __int64, MEM_CONTEXT);
private:
    bool QPtrInSource(const void * apPtr) const;
    bool QPtrInRows(const void * apPtr) const;
    void ConstructTables();
    HeapBlock * RequestHeapBlock(int ainBytes);
    bool TryUseBlockForAllocation(HeapBlock * apBlock, unsigned __int64 ainBytes, int aiSplitMin);
    HeapBlock * ExtendUsedSpace(unsigned __int64 ainBytes);
    void * PrepareBlockForUse(HeapBlock * apBlock, int & arOutBytes);
    void * BaseNonRowBlockAllocate(unsigned __int64 ainBytes, int & arOutBytes);
    void * BaseRowBlockAllocate(bhkThreadMemorySource::Row & arRow, int & arOutBytes, bool abAddPages);
    void * BaseBlockAllocate(unsigned __int64 ainBytes, int & arOutBytes);
    void * BaseAllocate(unsigned __int64 ainBytes, int & arOutBytes);
    void BaseNonRowBlockFree(void * apPtr);
    void BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr);
    void BaseBlockFree(void * apPtr, unsigned __int64 ainBytes);
    void BaseFree(void * apPtr, unsigned __int64 ainBytes);
    void AddFreeBlock(HeapBlock * apBlock, unsigned __int64 ainBytes);
    void RemoveFreeBlock(HeapBlock * apBlock, unsigned __int64 ainBytes);
    HeapBlock * MergeBlocksAdjacentTo(HeapBlock * apBlock);
    void MergeBlocksAdjacentToUpwards(HeapBlock * apBlock);
    void CleanEndBlocks();
    void DecommitPages(HeapBlock * apBlock);
    bool TryCommitPages(HeapBlock * apBlock);
    static int QSmallRowIndexForSize(unsigned __int64 aiSize);
    static int QLargeRowIndexForSize(unsigned __int64 aiSize);
    static int QLargeFreeTreeForSize(unsigned __int64 aiSize);
    bhkThreadMemorySource::BlockPage * AllocBlockPage(char *& arpOutBuffer, bool abAddPages);
    void FreeBlockPage(bhkThreadMemorySource::BlockPage * apPage, bhkThreadMemorySource::MegaBlockPage * apOwner);
    void FreeBlockPage(bhkThreadMemorySource::BlockPage * apPage);
    void ClearFullPages(bhkThreadMemorySource::Row * apRow);
    bhkThreadMemorySource::MegaBlockPage * AddrToMegaBlockPage(const void * apPtr) const;
    BSCriticalSection Lock;  // 0x10
    bhkThreadMemorySource::Row * pRowA;  // 0x38
    unsigned short * pSmallRowIndexA;  // 0x40
    unsigned short * pLargeRowIndexA;  // 0x48
    HeapBlock ** pListA;  // 0x50
    HeapBlockFreeHead ** pLargeFreeTreeA;  // 0x58
    HeapBlock * pFirstBlock;  // 0x60
    HeapBlock * pLastBlock;  // 0x68
    void * pMemoryRoot;  // 0x70
    char * pAllocBase;  // 0x78
    char * pBlockStart;  // 0x80
    char * pAllocEnd;  // 0x88
    char * pCommitEnd;  // 0x90
    char * pBlockPageCommit;  // 0x98
    char * pAddressSpaceEnd;  // 0xa0
    bhkThreadMemorySource::MegaBlockPage * pMegaBlockPageList;  // 0xa8
    bhkThreadMemorySource::MegaBlockPage * pCurrMegaBlockPageAlloc;  // 0xb0
    int iAddressSpaceSize;  // 0xb8
    int iTotalFreeBlockPages;  // 0xbc
    unsigned int uiUsedRows;  // 0xc0
    int iTotalAllocated;  // 0xc4
    int iTotalFreeBlocks;  // 0xc8
    int iTotalBlocks;  // 0xcc
    bool bAllowDecommits;  // 0xd0
};
