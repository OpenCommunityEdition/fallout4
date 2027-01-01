// The inline functions and templates of headers that the original's compiler wrote out for bhkWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/hknpbackfacecollisionmodifier.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/job/fullcloth/hclfullclothjob.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

template unsigned int Find<bhkIWorldStepListener *, ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *>, BSTArrayHeapAllocator, bhkIWorldStepListener *>(BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> const &, bhkIWorldStepListener *const &, unsigned int, ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *> const &);
template unsigned int Find<bhkIWorldStepListener *, BSTArrayHeapAllocator, bhkIWorldStepListener *>(BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> const &, bhkIWorldStepListener *const &);
template void hkArrayUtil::destruct<hclFullClothJob>(hclFullClothJob *, int, hkTrait::TraitBool<0>);
template BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> * hkAlignedAllocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>>(int, int, int);
template void hkAlignedDeallocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>>(BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> *);
template bhkIWorldStepListener *&& std::move<bhkIWorldStepListener *&>(bhkIWorldStepListener *&);
template BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock *);
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>();
template BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::BSTArrayConstIterator(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> const *);
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::BSTArrayConstIterator(hkRefPtr<hclClothInstance> const *);
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::BSTArrayIterator(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *);
template BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>();
template BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>();
template BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>();
template hkArray<hclFullClothJob, hkContainerHeapAllocator>::hkArray<hclFullClothJob, hkContainerHeapAllocator>();
template hkArrayBase<hclFullClothJob>::hkArrayBase<hclFullClothJob>();
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::~BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>();
template BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::~BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::~BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>();
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::~BSTArrayConstIterator<hkRefPtr<hclClothInstance>>();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::~BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>();
template BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::~BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>();
template BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::~BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>();
template hkArrayBase<hclFullClothJob>::~hkArrayBase<hclFullClothJob>();
template BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> & BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>::operator=(BSReadWriteLock &);
template BSTAtomicValue<int volatile> & BSTAtomicValue<int volatile>::operator=(int);
template BSTAtomicValue<unsigned int volatile> & BSTAtomicValue<unsigned int volatile>::operator=(unsigned int);
template bool BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::operator!=(BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> const &) const;
template bool BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::operator!=(BSTArrayConstIterator<hkRefPtr<hclClothInstance>> const &) const;
template bhkIWorldStepListener *& BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::operator[](unsigned int);
template bhkIWorldStepListener *const & BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hclTransformSet *& hkArrayBase<hclTransformSet *>::operator[](int);
template hclClothState const *const & hkArrayBase<hclClothState const *>::operator[](int) const;
template hclOperator const *const & hkArrayBase<hclOperator const *>::operator[](int) const;
template hkRefPtr<hclClothInstance> const & BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::operator*() const;
template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> & BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::operator*() const;
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>> & BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::operator++();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> & BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::operator++();
template bool ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *>::operator()(bhkIWorldStepListener *const &, bhkIWorldStepListener *const &) const;
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Add(bhkIWorldStepListener *&&);
template void BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Add(hkBlockStreamBase::Block *);
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Clear();
template void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bhkBipedOrientationController * BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::Create();
template hknpBackfaceCollisionModifier * BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::Create();
template int volatile BSTAtomicValue<int volatile>::Decrement();
template void BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::Destroy(bhkBipedOrientationController *);
template void BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::Destroy(hknpBackfaceCollisionModifier *);
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template int volatile BSTAtomicValue<int volatile>::Get() const;
template int BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::GetNumElements() const;
template void BSTSingletonSDM<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::InitSDM();
template void BSTSingletonSDM<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::KillSDM();
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template hkBlockStreamBase::Block * BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Next();
template void * BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::QBuffer();
template bhkBipedOrientationController *& BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::QInstancePtr();
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Sync(BSIntToType<0>);
template bool BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block *);
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::begin() const;
template hclClothInstance ** hkArrayBase<hclClothInstance *>::begin();
template hclTransformSet ** hkArrayBase<hclTransformSet *>::begin();
template hclFullClothJob * hkArrayBase<hclFullClothJob>::begin();
template void hkArrayBase<hclFullClothJob>::clear();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::end() const;
template unsigned int const * hkArrayBase<unsigned int>::end() const;
template hclClothInstance ** hkArrayBase<hclClothInstance *>::end();
template hclTransformSet ** hkArrayBase<hclTransformSet *>::end();
template int hkArrayBase<hclFullClothJob>::getCapacity() const;
template int hkArrayBase<hclClothInstance *>::getSize() const;
template int hkArrayBase<hclTransformSet *>::getSize() const;
template int hkArrayBase<hclFullClothJob>::getSize() const;
template int hkArrayBase<hclClothInstance *>::indexOf(hclClothInstance *const &, int, int) const;
template hkBool hkArrayBase<hclTransformSet *>::isEmpty() const;
template void hkRefPtr<hkTaskQueue>::setAndDontIncrementRefCount(hkTaskQueue *);
template void hkRefPtr<hknpBroadPhaseConfig>::setAndDontIncrementRefCount(hknpBroadPhaseConfig *);
template hclClothInstance * hkRefPtr<hclClothInstance>::val() const;
