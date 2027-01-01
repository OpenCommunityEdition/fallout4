// The inline functions and templates of headers that the original's compiler wrote out for BSClonePool.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bsclonepool.h"

template unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiAVObject *>(NiAVObject *);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::ConstructItems<NiAVObject *>(unsigned int, unsigned int, NiAVObject *);
template unsigned int Find<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, NiAVObject *>, BSTArrayHeapAllocator, NiAVObject *>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> const &, NiAVObject *const &, unsigned int, ArrayEqualFunctor<NiPointer<NiAVObject>, NiAVObject *> const &);
template unsigned int Find<NiPointer<NiAVObject>, BSTArrayHeapAllocator, NiAVObject *>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> const &, NiAVObject *const &);
template BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTSingletonSDM<BSClonePools, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSClonePools, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>();
template BSTSingletonSDMOpStaticBuffer<BSClonePools>::BSTSingletonSDMOpStaticBuffer<BSClonePools>();
template BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>();
template BSTSingletonSDM<BSClonePools, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSClonePools, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>();
template BSTSingletonSDMOpStaticBuffer<BSClonePools>::~BSTSingletonSDMOpStaticBuffer<BSClonePools>();
template BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::operator=(BSClonePools::ClonePool *);
template bool BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template NiPointer<NiAVObject> & BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSClonePools::ClonePool * BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bool ArrayEqualFunctor<NiPointer<NiAVObject>, NiAVObject *>::operator()(NiPointer<NiAVObject> const &, NiAVObject *const &) const;
template BSClonePools::ClonePool * BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Acquire(BSClonePools::ClonePool *);
template NiPointer<NiAVObject> & BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::QInitialized();
template BSClonePools & BSTSingletonSDM<BSClonePools, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSClonePools & BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::QInstance();
template BSClonePools *& BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::QInstancePtr();
template void BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Release(BSClonePools::ClonePool *);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::RemoveLast();
