#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkMallocAllocator : public hkMemoryAllocator {
public:
    hkMallocAllocator(int);
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
    static hkMemoryAllocator * m_defaultMallocAllocator;
    int m_align;  // 0x8
protected:
    unsigned int m_currentUsed;  // 0xc
    unsigned int m_peakUse;  // 0x10
};
