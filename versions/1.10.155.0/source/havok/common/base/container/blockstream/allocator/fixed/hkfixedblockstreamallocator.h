#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

struct hkContainerHeapAllocator;
namespace hkBlockStreamBase { struct Block; }

class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    hkCriticalSection m_criticalSection;  // 0x10
    hkBlockStreamBase::Block * m_blocks;  // 0x40
    hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator> m_freeList;  // 0x48
    int m_capacity;  // 0x58
    int m_minFreeListSize;  // 0x5c
    hkBool m_dontDeallocate;  // 0x60
    hkBool m_enableAllocationTimerInfo;  // 0x61
};
