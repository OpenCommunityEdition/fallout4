#pragma once
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkFixedSizeAllocator : public hkMemoryAllocator {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *);
    hkFreeList m_freeList;
};
