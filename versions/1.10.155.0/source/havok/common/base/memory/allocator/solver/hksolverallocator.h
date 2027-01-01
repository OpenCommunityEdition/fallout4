#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"


class hkSolverAllocator : public hkMemoryAllocator {
public:
    struct Element {
        HK_DECLARE_POD_TYPE();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Element);
        char *getEnd();
        char *m_start;
        int m_size;
    };
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkSolverAllocator();
    void setBuffer(void *, int);
    virtual ~hkSolverAllocator();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    bool canAllocSingleBlock(int);
    int getBufferSize() const;
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
private:
    void *allocate(int &, bool);
public:
    char *m_bufferStart;
    char *m_bufferEnd;
    char *m_currentEnd;
    int m_numAllocatedBlocks;
    unsigned __int64 m_peakUse;
    hkArrayBase<Element> m_freeElems;
    Element m_elemsBuf[64];
    hkCriticalSection m_criticalSection;
};
