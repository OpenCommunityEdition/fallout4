#pragma once
#include "bscore/memorydefs.h"

class IMemoryTracker;
struct MemoryStats;

class IMemoryStoreBase {
public:
    struct IBlockWalker;

    virtual ~IMemoryStoreBase();
    virtual unsigned __int64 Size(const void *) const = 0;
    virtual void GetMemoryStats(MemoryStats *) = 0;
#ifdef BETAVERSION
    // What each block is for, and where it came from.
    virtual void WalkBlocks(IMemoryStoreBase::IBlockWalker &arWalker);
    virtual void SetBlockAllocContext(const void *apBlock, MEM_CONTEXT aeContext);
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &areContext) const;
    virtual void SetBlockFreeContext(void *apBlock, MEM_CONTEXT aeContext);
    virtual void SetBlockAllocCheckPoint(const void *apBlock, unsigned int auiCheckPoint);
    virtual unsigned int GetBlockAllocCheckPoint(const void *apBlock) const;
    virtual void SetBlockFreeCheckPoint(void *apBlock, unsigned int auiCheckPoint);
    virtual void SetBlockAllocStackTrace(const void *apBlock, unsigned int auiStackTrace);
    virtual unsigned int GetBlockAllocStackTrace(const void *apBlock) const;
    virtual void SetBlockFreeStackTrace(void *apBlock, unsigned int auiStackTrace);
#endif
private:
    virtual bool ContainsBlockImpl(const void *) const = 0;
public:
    IMemoryStoreBase();
    bool ContainsBlock(void *) const;
};

class IMemoryStore : public IMemoryStoreBase {
    virtual void * AllocateAlignImpl(unsigned __int64, unsigned int) = 0;
    virtual void DeallocateAlignImpl(void *&) = 0;
    virtual void * TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
public:
    IMemoryStore();
    virtual ~IMemoryStore();
    void * AllocateAlign(IMemoryTracker * pTrack, bool bTrack, unsigned __int64 auiSize, unsigned int auiAlignment) {
        return AllocateAlignImpl(auiSize, auiAlignment);
    }
    void * TryAllocate(IMemoryTracker * pTrack, bool bTrack, unsigned __int64 auiSize, unsigned int auiAlignment) {
        return TryAllocateImpl(auiSize, auiAlignment);
    }
    void DeallocateAlign(IMemoryTracker * pTrack, bool bTrack, void *& apFreeBlock) {
        DeallocateAlignImpl(apFreeBlock);
        apFreeBlock = 0;
    }
private:
    virtual bool ContainsBlockImpl(const void *) const = 0;
public:
    static const unsigned int MIN_ALIGN_SIZE;
private:
    static const unsigned int MIN_MEM_SIZE;
};
