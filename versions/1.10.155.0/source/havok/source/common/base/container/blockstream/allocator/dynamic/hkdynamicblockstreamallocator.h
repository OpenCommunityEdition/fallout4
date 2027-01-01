#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

struct hkContainerHeapAllocator;
namespace hkBlockStreamBase { struct Block; }

class hkDynamicBlockStreamAllocator : public hkBlockStreamAllocator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    hkCriticalSection m_criticalSection;  // 0x10
    hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator> m_blocks;  // 0x38
    hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator> m_freeList;  // 0x48
    int m_maxBytesUsed;  // 0x58
};
