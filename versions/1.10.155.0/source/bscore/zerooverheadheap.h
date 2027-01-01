#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/imemoryheap.h"
#include "bscore/memorydefs.h"

struct HeapStats;
struct MemoryStats;

class ZeroOverheadHeap : public IMemoryHeap {
public:
    ZeroOverheadHeap(unsigned __int64 aiSize, const char * apName, unsigned int aiPageSizeFlag);
    virtual ~ZeroOverheadHeap();
    virtual const char * GetName() const;
    virtual void * Allocate(unsigned __int64, unsigned int);
    virtual void Deallocate(void *, unsigned int);
    virtual bool PointerInHeap(const void * apPointer) const;
    virtual unsigned __int64 Size(const void * apMem) const;
    virtual unsigned __int64 TotalSize(const void * apMem) const;
    virtual unsigned int GetPageSize() const;
    virtual void GetHeapStats(HeapStats *, bool);
    virtual void GetMemoryStats(MemoryStats * apStats);
    virtual bool ShouldTrySmallBlockPools(unsigned __int64 auiSize, MEM_CONTEXT aeContext);
#ifdef BETAVERSION
    virtual void CheckHeapIntegrity();
    virtual int OutputBucketInfo(IMemoryManagerFile *apFile);
    virtual int OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk);
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &areContext) const;
#endif
protected:
    virtual void * AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual bool ContainsBlockImpl(const void * apPointer) const;
    unsigned __int64 iSize;  // 0x8
    const char * pName;  // 0x10
    void * pHeap;  // 0x18
    void * pCurrentFree;  // 0x20
    int iAllocations;  // 0x28
    BSSpinLock Lock;  // 0x2c
};

class UnitTestZeroOverheadHeap : public ZeroOverheadHeap {
public:
    UnitTestZeroOverheadHeap(unsigned int auiSize, const char * apName, unsigned int auiPageSizeFlag);
    virtual ~UnitTestZeroOverheadHeap();
    const void * QHeap();
};
