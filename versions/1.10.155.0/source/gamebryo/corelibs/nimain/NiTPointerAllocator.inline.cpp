// The inline functions and templates of headers that the original's compiler wrote out for NiTPointerAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSSmallBlockAllocatorUtil { class __declspec(dllexport) UserPoolBase; }
class __declspec(dllexport) MemoryManager;

#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.local.h"

template BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock>::Allocate();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void * BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSPointerAllocatorPageAllocator>::ExternalAlloc(BSSmallBlockAllocatorUtil::Pool &);

#ifdef BETAVERSION
template void BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSPointerAllocatorPageAllocator, BSNonReentrantSpinLock>::Unlock();
#endif
