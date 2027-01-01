#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"


namespace `anonymous-namespace' {

class bhkLifoAllocator : public hkMemoryAllocator {
    bhkLifoAllocator(const `anonymous-namespace'::bhkLifoAllocator &);
public:
    bhkLifoAllocator();
    virtual ~bhkLifoAllocator();
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
private:
    const `anonymous-namespace'::bhkLifoAllocator & operator=(const `anonymous-namespace'::bhkLifoAllocator &);
};

}  // namespace `anonymous-namespace'
