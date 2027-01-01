#pragma once
#include "bscore/imemorystore.h"

class ScrapHeap;
struct MemoryStats;

class ScrapHeap : public IMemoryStore {
public:
    struct Block {
        unsigned __int64 SizeFlags;  // 0x0
        ScrapHeap::Block * pPrev;  // 0x8
    };
    struct FreeBlock : public ScrapHeap::Block {
        ScrapHeap::FreeBlock * pLeft;  // 0x10
        ScrapHeap::FreeBlock * pRight;  // 0x18
    };
    struct FreeTreeNode : public ScrapHeap::FreeBlock {
        ScrapHeap::FreeTreeNode ** ppRoot;  // 0x20
        ScrapHeap::FreeTreeNode * pLeftNode;  // 0x28
        ScrapHeap::FreeTreeNode * pRightNode;  // 0x30
        unsigned __int64 ParentAndBlack;  // 0x38
    };
private:
    virtual void * AllocateAlignImpl(unsigned __int64 aSize, unsigned int aAlignment);
    virtual void DeallocateAlignImpl(void *& apBlock);
    virtual bool ContainsBlockImpl(const void * apBlock) const;
    ScrapHeap(const ScrapHeap &);
public:
    ScrapHeap(unsigned __int64 aReserveSize, unsigned __int64 aMinCommit);
    virtual ~ScrapHeap();
    void * Allocate(unsigned __int64, const char *, int, unsigned __int64);
    void * Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
    void Deallocate(void * apMem);
    virtual void GetMemoryStats(MemoryStats *);
    virtual unsigned __int64 Size(const void * apMem) const;
#ifdef BETAVERSION
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &areContext) const;
#endif
    bool IsHeapOf(const void * apMem) const;
    void SetKeepPages();
    void ClearKeepPages();
    void Clean();
    unsigned __int64 QTotalAllocated() const { return TotalAllocated; }
    unsigned int QTotalAllocations() const { return TotalAllocatedBlocks; }
    static unsigned int QMaxMemory();
    static void SetMaxMemory(unsigned int auiMaxMemory);
private:
    ScrapHeap & operator=(const ScrapHeap &);
    static unsigned int GetSmallBlockIndex(unsigned __int64 aSize);
    ScrapHeap::Block * GetSuccessor(ScrapHeap::Block * apBlock) const;
    void InsertFreeBlock(ScrapHeap::FreeBlock * apBlock);
    void RemoveFreeBlock(ScrapHeap::FreeBlock * apBlock);
public:
    static const unsigned __int64 BlockAlignC;
    static const unsigned __int64 BlockMinSizeC;
private:
    static const unsigned __int64 MaxSmallBlockSizeC;
    static const unsigned __int64 MaxSmallBlockC;
    static const unsigned __int64 PhysPageSizeC;
    ScrapHeap::FreeBlock * pSmallBlockA[6];  // 0x8
    ScrapHeap::FreeTreeNode * pFreeList;  // 0x38
    ScrapHeap::Block * pLastBlock;  // 0x40
    void * pBaseAddress;  // 0x48
    char * pEndAddress;  // 0x50
    char * pCommitEnd;  // 0x58
    unsigned __int64 ReserveSize;  // 0x60
    unsigned __int64 MinCommit;  // 0x68
    unsigned __int64 TotalAllocated;  // 0x70
    unsigned int KeepPagesRequest;  // 0x78
    unsigned int TotalFreeBlocks;  // 0x7c
    unsigned int FreeSmallBlocks;  // 0x80
    unsigned int TotalAllocatedBlocks;  // 0x84
    unsigned int PMPBarrier;  // 0x88
#ifdef BETAVERSION
public:
    void CheckReset();
private:
    void Validate();
#endif
};

#ifdef BETAVERSION
class ScrapHeapLeakChecker {
public:
    ScrapHeapLeakChecker();
    ~ScrapHeapLeakChecker();
private:
    ScrapHeap *pStartingHeap;
    unsigned __int64 StartingBytes;
    unsigned int StartingAllocations;
};
#endif
