#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkContainerHeapAllocator;
namespace hkBlockStreamBase { struct Block; }

class __declspec(align(16)) hkFixedBlockStreamAllocator : public hkBlockStreamAllocator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkFixedBlockStreamAllocator);
    virtual void blockAllocBatch(hkBlockStreamBase::Block **, int);
    virtual void blockFreeBatch(hkBlockStreamBase::Block **, int);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual int getCapacity() const;
    void init(void *, int);
    void init(int);
    void clear();
    virtual void freeAllRemainingAllocations();
    hkFixedBlockStreamAllocator(int);
    virtual ~hkFixedBlockStreamAllocator();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
private:
    void rebuildFreelist();
public:
    hkCriticalSection m_criticalSection;
    __declspec(align(16)) hkBlockStreamBase::Block *m_blocks;
    hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator> m_freeList;
    int m_capacity;
    int m_minFreeListSize;
    hkBool m_dontDeallocate;
    hkBool m_enableAllocationTimerInfo;
};
