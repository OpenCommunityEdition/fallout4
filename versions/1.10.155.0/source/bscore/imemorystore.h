#pragma once

class IMemoryTracker;
struct MemoryStats;

class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
    virtual unsigned __int64 Size(const void *) const = 0;
    virtual void GetMemoryStats(MemoryStats *) = 0;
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
