#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"


namespace {

class bhkLifoAllocator : public hkMemoryAllocator {
    bhkLifoAllocator(const bhkLifoAllocator &);
public:
    bhkLifoAllocator();
    virtual ~bhkLifoAllocator();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
private:
    const bhkLifoAllocator &operator=(const bhkLifoAllocator &);
};

}  // namespace
