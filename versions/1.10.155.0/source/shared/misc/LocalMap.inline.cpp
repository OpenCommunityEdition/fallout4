// The inline functions and templates of headers that the original's compiler wrote out for LocalMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/imagespaceeffect.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/misc/localmap.h"
#include "shared/tesforms/world/tesobjectcell.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int ArrayPartitionRecursive<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *), unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::ConstructItems<TESObjectCELL *const &>(unsigned int, unsigned int, TESObjectCELL *const &);
template void QuickSort<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *));
template BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<BSShaderAccumulator>::NiPointer();
template NiPointer<NiCamera>::NiPointer();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<BSShaderAccumulator>::~NiPointer();
template NiPointer<NiCamera>::~NiPointer();
template BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::operator=(LocalMapCamera::DefaultState *);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator=(TESCameraState *);
template NiPointer<BSShaderAccumulator> & NiPointer<BSShaderAccumulator>::operator=(BSShaderAccumulator *);
template NiPointer<NiCamera> & NiPointer<NiCamera>::operator=(NiCamera *);
template TESObjectCELL *& BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::operator[](unsigned int);
template LocalMapCamera::DefaultState * BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template TESCameraState * BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSShaderAccumulator * NiPointer<BSShaderAccumulator>::operator->() const;
template LocalMapCamera::DefaultState * BSTSmartPointerIntrusiveRefCount<LocalMapCamera::DefaultState>::Acquire(LocalMapCamera::DefaultState *);
template TESCameraState * BSTSmartPointerIntrusiveRefCount<TESCameraState>::Acquire(TESCameraState *);
template BSShaderAccumulator * NiPointer<BSShaderAccumulator>::Acquire(BSShaderAccumulator *);
template NiCamera * NiPointer<NiCamera>::Acquire(NiCamera *);
template unsigned int BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Add(TESObjectCELL *const &);
template unsigned int BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template ImageSpaceEffect *const & NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::GetAt(unsigned int) const;
template LocalMapCamera::DefaultState * BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template TESObjectCELL *const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSScaleformManager & BSTSingletonSDM<BSScaleformManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSScaleformManager & BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstance();
template BSScaleformManager *& BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstancePtr();
template unsigned int BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template struct Emit<const BSTPoint3<float, BSTPointDefaultOps<float> > & (TESCamera::*)(), &TESCamera::QTranslationInput>;
template void BSTSmartPointerIntrusiveRefCount<LocalMapCamera::DefaultState>::Release(LocalMapCamera::DefaultState *);
template void BSTSmartPointerIntrusiveRefCount<TESCameraState>::Release(TESCameraState *);
template void NiPointer<BSShaderAccumulator>::Release(BSShaderAccumulator *);
template void NiPointer<NiCamera>::Release(NiCamera *);
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);

#ifdef BETAVERSION
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
