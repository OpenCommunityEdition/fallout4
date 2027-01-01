#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkRecallAllocator : public hkMemoryAllocator {
public:
    struct Header {
        int getRequestedSize() const;
        int getPayloadSize() const;
        void * getPayload();
        const void * getPayload() const;
        const hkRecallAllocator::Header * getNext() const;
    protected:
        hkRecallAllocator::Header * m_next;  // 0x0
        int m_requestedSize;  // 0x8
        int m_payloadSize;  // 0xc
    };
    hkRecallAllocator(hkMemoryAllocator *);
    void init(hkMemoryAllocator *);
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
    const hkRecallAllocator::Header * getHead() const;
protected:
    hkCriticalSection m_criticalSection;  // 0x8
    hkMemoryAllocator * m_alloc;  // 0x30
    hkMemoryAllocator::MemoryStatistics m_stats;  // 0x38
    hkRecallAllocator::Header * m_head;  // 0x68
};
