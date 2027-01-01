#include "gamebryo/corelibs/nimain/nitpointerallocatorsinglethread.local.h"

void *_NiMalloc(unsigned __int64);
void _NiFree(void *);

namespace {

void *BSPointerAllocatorPageAllocatorSingleThread::Allocate(unsigned __int64 aiSize) {
    void *p_NiMalloc = _NiMalloc(aiSize);
    return p_NiMalloc;
}

void BSPointerAllocatorPageAllocatorSingleThread::Deallocate(void *apPagePtr) {
    _NiFree(apPagePtr);
}

}  // namespace
