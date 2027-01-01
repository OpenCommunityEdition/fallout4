#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"

namespace hkBlockStreamBase { struct Block; }

class hkBlockStreamAllocator : public hkReferencedObject {
public:
    virtual void blockAllocBatch(hkBlockStreamBase::Block **, int) = 0;
    virtual void blockFreeBatch(hkBlockStreamBase::Block **, int) = 0;
    virtual int getBytesUsed() const = 0;
    virtual int getMaxBytesUsed() const = 0;
    virtual int getCapacity() const = 0;
    virtual void freeAllRemainingAllocations() = 0;
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
