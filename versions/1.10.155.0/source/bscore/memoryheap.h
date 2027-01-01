#pragma once
#include "bscore/abstractheap.h"

class HeapBlock;
class HeapBlockFreeHead;
struct HeapStats;

class MemoryHeap : public AbstractHeap {
public:
    MemoryHeap(unsigned __int64 aiSize, unsigned __int64 aiInitialSize, const char * apName, unsigned int aJunk);
    MemoryHeap(unsigned __int64 aiSize, unsigned __int64 aiInitialSize, const char * apName, bool abSupportsSwapping, bool abAllowDecommits);
    virtual ~MemoryHeap();
    virtual void * Allocate(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void Deallocate(void *, unsigned int);
    virtual unsigned __int64 Size(const void * apPointer) const;
    virtual unsigned __int64 TotalSize(const void * apPointer) const;
    virtual void GetHeapStats(HeapStats * apStats, bool abFullBlockInfo);
#ifdef BETAVERSION
    virtual int OutputBucketInfo(IMemoryManagerFile *apFile);
    virtual int OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk);
#endif
    int GetCalculatedMemoryUsed();
    int GetReportedMemoryUsed();
protected:
    void CriticalSectionEnter(char *);
    void CriticalSectionLeave();
    virtual void * DoHeapAllocation(unsigned __int64 aiSize, unsigned __int64 aiInitialSize);
    virtual void DoHeapFree(void * apPtr);
    virtual unsigned __int64 CreateMorePages(void * apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiRequestedBytes);
    virtual unsigned __int64 CleanExtraPages(void * apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes);
    virtual void DecommitPages(HeapBlock * apBlock);
    bool BlockIsInHeap(const void * apPointer) const;
    bool bDeletingHeap;  // 0x2a8
};

class UnitTestMemoryHeap : public MemoryHeap {
public:
    UnitTestMemoryHeap(unsigned __int64 aiSize, unsigned __int64 aiInitialSize, const char * apName, bool abSupportsSwapping, bool abAllowDecommits);
    virtual ~UnitTestMemoryHeap();
    bool TestMergeFreeBlocks(void * apFirstBlock, void * apSecondBlock);
    void DeallocateWithoutDefragment(void * apPointer);
    const unsigned int QLargeBlockSize();
    const HeapBlockFreeHead * QLargeBlockTree(unsigned int auiSize);
    const HeapBlock * QSmallBlockList(unsigned int auiSize);
    const unsigned int QAlignSize();
};
