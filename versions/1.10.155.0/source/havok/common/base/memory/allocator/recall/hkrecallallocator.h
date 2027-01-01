#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"

class hkRecallAllocator : public hkMemoryAllocator {
public:
    struct Header {
        int getRequestedSize() const;
        int getPayloadSize() const;
        void *getPayload();
        const void *getPayload() const;
        const Header *getNext() const;
    protected:
        Header *m_next;
        int m_requestedSize;
        int m_payloadSize;
    };
    hkRecallAllocator(hkMemoryAllocator *);
    void init(hkMemoryAllocator *);
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
    const Header *getHead() const;
protected:
    hkCriticalSection m_criticalSection;
    hkMemoryAllocator *m_alloc;
    hkMemoryAllocator::MemoryStatistics m_stats;
    Header *m_head;
};
