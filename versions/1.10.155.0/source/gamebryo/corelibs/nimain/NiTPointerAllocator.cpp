#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.local.h"

void *_NiMalloc(unsigned __int64);
void _NiFree(void *);
namespace { extern BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock> *pAlloc; }

namespace {

void *BSPointerAllocatorPageAllocator::Allocate(unsigned __int64 aiSize) {
    void *p_NiMalloc = _NiMalloc(aiSize);
    return p_NiMalloc;
}

void BSPointerAllocatorPageAllocator::Deallocate(void *apPagePtr) {
    _NiFree(apPagePtr);
}

}  // namespace

void BSPointerAllocator::Deallocate(void *p) {
    pAlloc->Deallocate(p);
}
