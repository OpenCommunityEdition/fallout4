#pragma once
#include "bscore/imemorystore.h"
#include "bscore/memorydefs.h"

struct HeapStats;
class IMemoryManagerFile;

class IMemoryHeap : public IMemoryStore {
public:
    virtual const char * GetName() const = 0;
    virtual void * Allocate(unsigned __int64, unsigned int) = 0;
    virtual void Deallocate(void *, unsigned int) = 0;
    virtual bool PointerInHeap(const void *) const = 0;
    virtual unsigned __int64 TotalSize(const void *) const = 0;
    virtual void GetHeapStats(HeapStats *, bool) = 0;
    virtual bool ShouldTrySmallBlockPools(unsigned __int64, MEM_CONTEXT) = 0;
#ifdef BETAVERSION
    virtual void CheckHeapIntegrity() = 0;
    virtual int OutputBucketInfo(IMemoryManagerFile *apFile) = 0;
    virtual int OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk) = 0;
#endif
    virtual unsigned int GetPageSize() const = 0;
    virtual ~IMemoryHeap();
private:
    virtual void * AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void DeallocateAlignImpl(void *& apFreeBlock);
    virtual bool ContainsBlockImpl(const void * apBlock) const;
};
