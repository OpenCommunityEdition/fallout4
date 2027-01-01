#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"

struct hkContainerHeapAllocator;
namespace hkBlockStreamBase { struct Block; }

class hkDynamicBlockStreamAllocator : public hkBlockStreamAllocator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDynamicBlockStreamAllocator);
    hkDynamicBlockStreamAllocator(int);
    virtual ~hkDynamicBlockStreamAllocator();
    virtual void blockAllocBatch(hkBlockStreamBase::Block **, int);
    virtual void blockFreeBatch(hkBlockStreamBase::Block **, int);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual int getCapacity() const;
    virtual void freeAllRemainingAllocations();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    void releaseUnusedBlocks();
protected:
    void expand(int);
    hkCriticalSection m_criticalSection;
    hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator> m_blocks;
    hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator> m_freeList;
    int m_maxBytesUsed;
};
