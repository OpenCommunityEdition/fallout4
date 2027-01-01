// The inline functions and templates of headers that the original's compiler wrote out for BSRenderPass.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSSmallBlockAllocatorUtil { class __declspec(dllexport) UserPoolBase; }

#include "bscore/bssmallblockallocator.h"
#include "bsshader/debrisinstancegroup.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/bsnonreentrantspinlock.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#endif

template NiPointer<NVFlex::DebrisInstanceGroupPass>::NiPointer(NVFlex::DebrisInstanceGroupPass *);
template NiPointer<NVFlex::DebrisInstanceGroupPass>::~NiPointer();

#ifdef BETAVERSION
template BSSmallBlockAllocatorUtil::TLockingUserPool<96, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<96, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<96, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<96, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<96, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<96, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
#endif
