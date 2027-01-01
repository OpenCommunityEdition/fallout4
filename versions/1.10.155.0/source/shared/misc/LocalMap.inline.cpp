// The inline functions and templates of headers that the original's compiler wrote out for LocalMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/camera/tescamerastate.h"
#include "shared/tesforms/world/tesobjectcell.h"

template unsigned int ArrayPartitionRecursive<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *), unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::ConstructItems<TESObjectCELL *const &>(unsigned int, unsigned int, TESObjectCELL *const &);
template void QuickSort<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *));
template BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>();
template BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::operator=(TESCameraState *);
template TESObjectCELL *& BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESCameraState * BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template TESCameraState * BSTSmartPointerIntrusiveRefCount<TESCameraState>::Acquire(TESCameraState *);
template unsigned int BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Add(TESObjectCELL *const &);
template unsigned int BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template ImageSpaceEffect *const & NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::GetAt(unsigned int) const;
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template TESObjectCELL *const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSScaleformManager & BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSScaleformManager & BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstance();
template BSScaleformManager *& BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstancePtr();
template unsigned int BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTSmartPointerIntrusiveRefCount<TESCameraState>::Release(TESCameraState *);
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
