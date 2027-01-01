#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkLifoAllocator : public hkMemoryAllocator {
public:
    class Implementation;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkLifoAllocator(int);
    void init(hkMemoryAllocator *, hkMemoryAllocator *, hkMemoryAllocator *);
    void quit(hkMemoryAllocator **);
    virtual void *blockAlloc(int);
    void *fastBlockAlloc(int numBytesIn);
    virtual void blockFree(void *, int);
    void fastBlockFree(void *p, int numBytesIn);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void getMemoryStatistics(MemoryStatistics &) const {}
    virtual int getAllocatedSize(const void *, int numBytes) const { return numBytes; }
    bool isEmpty() const;
    int numExternalAllocations() const;
protected:
    void *allocateFromNewSlab(int);
    void popNonLifoFrees();
    void slowBlockFree(void *, int);
    void insertNonLifoFree(void *, int);
    Implementation *m_impl;
    const int m_slabSize;
    void *m_cur;
    void *m_end;
    void *m_firstNonLifoEnd;
    void *m_cachedEmptySlab;
    hkMemoryAllocator *m_slabAllocator;
    hkMemoryAllocator *m_largeAllocator;
    hkMemoryAllocator *m_internalAllocator;
};

#include "havok/common/base/memory/allocator/lifo/hklifoallocator.inl"
