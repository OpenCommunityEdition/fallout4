#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkMallocAllocator : public hkMemoryAllocator {
public:
    hkMallocAllocator(int aiValue) : m_align(aiValue), m_currentUsed(0), m_peakUse(0) {}
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
    static hkMemoryAllocator *m_defaultMallocAllocator;
    int m_align;
protected:
    unsigned int m_currentUsed;
    unsigned int m_peakUse;
};
