// The inline functions and templates of headers that the original's compiler wrote out for NiTPointerAllocatorSingleThread.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssmallblockallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerallocatorsinglethread.local.h"

template BSSmallBlockAllocatorUtil::ExternalPoolAllocatorSingleThread<24, BSPointerAllocatorPageAllocatorSingleThread>::ExternalPoolAllocatorSingleThread(unsigned __int64);
template BSSmallBlockAllocatorUtil::ExternalPoolAllocatorBase<24, BSPointerAllocatorPageAllocatorSingleThread>::~ExternalPoolAllocatorBase();
template BSSmallBlockAllocatorUtil::ExternalPoolAllocatorSingleThread<24, BSPointerAllocatorPageAllocatorSingleThread>::~ExternalPoolAllocatorSingleThread();
template void * BSSmallBlockAllocatorUtil::ExternalPoolAllocatorSingleThread<24, BSPointerAllocatorPageAllocatorSingleThread>::Allocate();
template void BSSmallBlockAllocatorUtil::ExternalPoolAllocatorSingleThread<24, BSPointerAllocatorPageAllocatorSingleThread>::Deallocate(void *);
template void * BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSPointerAllocatorPageAllocatorSingleThread>::ExternalAlloc(BSSmallBlockAllocatorUtil::Pool &);
