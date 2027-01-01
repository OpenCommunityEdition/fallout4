#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/nitabstractpoolallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.local.h"

namespace { extern BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock> *pAlloc; }
void *_NiMalloc(unsigned __int64);
void _NiFree(void *);

BSSpinLock NiTAbstractPoolAllocator<unsigned __int64>::ms_kSpinLock;

namespace {

void *BSPointerAllocatorPageAllocator::Allocate(unsigned __int64 aiSize) {
    void *p_NiMalloc = _NiMalloc(aiSize);
    return p_NiMalloc;
}

void BSPointerAllocatorPageAllocator::Deallocate(void *apPagePtr) {
    _NiFree(apPagePtr);
}

}  // namespace

void *BSPointerAllocator::Allocate() {
    void *presult = pAlloc->Allocate();
    *static_cast<unsigned __int64 *>(presult) = 0;
    static_cast<unsigned __int64 *>(presult)[1] = 0;
    static_cast<unsigned __int64 *>(presult)[2] = 0;
    return presult;
}

void BSPointerAllocator::Deallocate(void *p) {
    pAlloc->Deallocate(p);
}
