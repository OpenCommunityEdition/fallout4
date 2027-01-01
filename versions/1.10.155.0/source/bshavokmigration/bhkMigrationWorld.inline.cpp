// The inline functions and templates of headers that the original's compiler wrote out for bhkMigrationWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ahkpWorld;
class __declspec(dllexport) hkSerializableCinfo;
class __declspec(dllexport) bhkWorldCinfo;
class __declspec(dllexport) hkFixedBlockStreamAllocator;
class __declspec(dllexport) hkpCollisionFilter;
class __declspec(dllexport) bhkMigrationWorld;
class __declspec(dllexport) hkpWorldCinfo;
class __declspec(dllexport) bhkRefObject;
class __declspec(dllexport) bhkSerializable;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics2012/dynamics/world/hkpworld.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::Add<bhkAction *>(bhkAction *);
#endif
#ifndef BETAVERSION
template void BSSwap<hkpEntity *>(hkpEntity *&, hkpEntity *&);
#endif
#ifndef BETAVERSION
template void BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::ConstructItems<hkpPhantom *const &>(unsigned int, unsigned int, hkpPhantom *const &);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::ConstructItems<bhkAction *>(unsigned int, unsigned int, bhkAction *);
#endif
#ifndef BETAVERSION
template unsigned int Find<bhkIWorldStepListener *, ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *>, BSTArrayHeapAllocator, bhkIWorldStepListener *>(BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> const &, bhkIWorldStepListener *const &, unsigned int, ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<bhkIWorldStepListener *, BSTArrayHeapAllocator, bhkIWorldStepListener *>(BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> const &, bhkIWorldStepListener *const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<hkpPhantom *, ArrayEqualFunctor<hkpPhantom *, hkpPhantom *>, BSTArrayHeapAllocator, hkpPhantom *>(BSTArray<hkpPhantom *, BSTArrayHeapAllocator> const &, hkpPhantom *const &, unsigned int, ArrayEqualFunctor<hkpPhantom *, hkpPhantom *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<hkpPhantom *, BSTArrayHeapAllocator, hkpPhantom *>(BSTArray<hkpPhantom *, BSTArrayHeapAllocator> const &, hkpPhantom *const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<NiPointer<bhkAction>, ArrayEqualFunctor<NiPointer<bhkAction>, bhkAction *>, BSTArrayHeapAllocator, bhkAction *>(BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator> const &, bhkAction *const &, unsigned int, ArrayEqualFunctor<NiPointer<bhkAction>, bhkAction *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<NiPointer<bhkAction>, BSTArrayHeapAllocator, bhkAction *>(BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator> const &, bhkAction *const &);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::constructWithCopy<bhkEntityListener *>(bhkEntityListener **, int, bhkEntityListener *const &, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<bhkEntityListener *>(bhkEntityListener **, int, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkpEntity *>(hkpEntity **, int, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template hkpEntity ** hkAllocateStack<hkpEntity *>(int, char const *);
#endif
template void hkDeallocateStack<hkpEntity *>(hkpEntity **, int);
template bhkIWorldStepListener *&& std::move<bhkIWorldStepListener *&>(bhkIWorldStepListener *&);
template hkpEntity *&& std::move<hkpEntity *&>(hkpEntity *&);
template hkpPhantom *&& std::move<hkpPhantom *&>(hkpPhantom *&);
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#ifndef BETAVERSION
template BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkAction>>::BSTArrayConstIterator(NiPointer<bhkAction> const *);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkAction>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<bhkAction>> const &);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>>::BSTArrayIterator(NiPointer<bhkAction> *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>>::BSTArrayIterator(BSTArrayIterator<NiPointer<bhkAction>> const &);
#endif
#ifndef BETAVERSION
template NiPointer<bhkAction>::NiPointer(bhkAction *);
#endif
#ifndef BETAVERSION
template hkArray<bhkEntityListener *, hkContainerHeapAllocator>::hkArray();
#endif
template hkArray<hkpEntity *, hkContainerHeapAllocator>::hkArray();
#ifndef BETAVERSION
template hkArrayBase<bhkEntityListener *>::hkArrayBase();
#endif
template hkArrayBase<hkpEntity *>::hkArrayBase();
template hkFlags<hkMemorySystem::FlagBits, int>::hkFlags(int);
#ifndef BETAVERSION
template hkFlags<hkpHavokSnapshot::SnapshotOptionsBits, int>::hkFlags(int);
#endif
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::~BSTArray();
#ifndef BETAVERSION
template BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkAction>>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template NiPointer<bhkAction>::~NiPointer();
#endif
#ifndef BETAVERSION
template hkArray<bhkEntityListener *, hkContainerHeapAllocator>::~hkArray();
#endif
template hkArray<hkpEntity *, hkContainerHeapAllocator>::~hkArray();
#ifndef BETAVERSION
template hkArrayBase<bhkEntityListener *>::~hkArrayBase();
#endif
template hkArrayBase<hkpEntity *>::~hkArrayBase();
template hkLocalArray<hkpEntity *>::~hkLocalArray();
template hkRefPtr<hkWorldMemoryAvailableWatchDog>::~hkRefPtr();
template hkRefPtr<hkpCollisionFilter>::~hkRefPtr();
template hkRefPtr<hkpConvexListFilter>::~hkRefPtr();
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>> const & BSTArrayIterator<NiPointer<bhkAction>>::operator=(BSTArrayIterator<NiPointer<bhkAction>> const &);
#endif
template void hkEnum<hkpWorldCinfo::BroadPhaseBorderBehaviour, signed char>::operator=(hkpWorldCinfo::BroadPhaseBorderBehaviour);
template void hkEnum<hkpWorldCinfo::SimulationType, signed char>::operator=(hkpWorldCinfo::SimulationType);
#ifndef BETAVERSION
template bool NiPointer<bhkAction>::operator==(bhkAction *) const;
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<NiPointer<bhkAction>>::operator!=(BSTArrayConstIterator<NiPointer<bhkAction>> const &) const;
#endif
template bhkIWorldStepListener *const & BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hkpPhantom *& BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkpPhantom *const & BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#ifndef BETAVERSION
template NiPointer<bhkAction> const & BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif
#ifndef BETAVERSION
template bhkEntityListener *& hkArrayBase<bhkEntityListener *>::operator[](int);
#endif
#ifndef BETAVERSION
template bhkEntityListener *const & hkArrayBase<bhkEntityListener *>::operator[](int) const;
#endif
template hkpEntity *& hkArrayBase<hkpEntity *>::operator[](int);
#ifndef BETAVERSION
template bhkAction * NiPointer<bhkAction>::operator->() const;
#endif
#ifndef BETAVERSION
template NiPointer<bhkAction> & BSTArrayIterator<NiPointer<bhkAction>>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>> & BSTArrayIterator<NiPointer<bhkAction>>::operator++();
#endif
#ifndef BETAVERSION
template bool ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *>::operator()(bhkIWorldStepListener *const &, bhkIWorldStepListener *const &) const;
#endif
#ifndef BETAVERSION
template bool ArrayEqualFunctor<hkpPhantom *, hkpPhantom *>::operator()(hkpPhantom *const &, hkpPhantom *const &) const;
#endif
#ifndef BETAVERSION
template bool ArrayEqualFunctor<NiPointer<bhkAction>, bhkAction *>::operator()(NiPointer<bhkAction> const &, bhkAction *const &) const;
#endif
#ifndef BETAVERSION
template bhkAction * NiPointer<bhkAction>::Acquire(bhkAction *);
#endif
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Add(bhkIWorldStepListener *&&);
template unsigned int BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::Add(hkpPhantom *&&);
template unsigned int BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::Add(hkpPhantom *const &);
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::AddUninitialized();
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::AddUninitialized();
#endif
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::Clear(bool);
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template bhkMigrationCollisionFilter * BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>::Create();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>::Destroy(bhkMigrationCollisionFilter *);
#endif
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template struct Emit<const hkArray<bhkEntityListener *, hkContainerHeapAllocator> & (bhkMigrationWorld::*)(), &bhkMigrationWorld::GetEntityListeners>;
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<bhkAction>>);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<bhkMigrationCollisionFilter, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<bhkMigrationCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>>>::InitSDM();
#endif
template bool BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
#ifndef BETAVERSION
template void BSTSingletonSDM<bhkMigrationCollisionFilter, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<bhkMigrationCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>>>::KillSDM();
#endif
template void BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>::QBuffer();
#endif
#ifndef BETAVERSION
template bhkMigrationCollisionFilter *& BSTSingletonSDMBase<BSTSDMTraits<bhkMigrationCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>>>::QInstancePtr();
#endif
#ifndef BETAVERSION
template void NiPointer<bhkAction>::Release(bhkAction *);
#endif
template void BSTArray<hkpPhantom *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>> BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<bhkAction>>);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>> BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<bhkAction>>);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void NiTFlags<unsigned short, bhkNiCollisionObject>::SetBit(bool, unsigned short);
#endif
#ifndef BETAVERSION
template void hkArrayBase<bhkEntityListener *>::_clearAndDeallocate(hkMemoryAllocator &);
#endif
template void hkArrayBase<hkpEntity *>::_clearAndDeallocate(hkMemoryAllocator &);
#ifndef BETAVERSION
template void hkArrayBase<bhkEntityListener *>::_pushBack(hkMemoryAllocator &, bhkEntityListener *const &);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>> BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::begin();
#endif
template hkpEntity ** hkArrayBase<hkpEntity *>::begin();
#ifndef BETAVERSION
template void hkArrayBase<bhkEntityListener *>::clear();
#endif
template void hkArrayBase<hkpEntity *>::clear();
#ifndef BETAVERSION
template void hkArray<bhkEntityListener *, hkContainerHeapAllocator>::clearAndDeallocate();
#endif
template void hkArray<hkpEntity *, hkContainerHeapAllocator>::clearAndDeallocate();
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkAction>> BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator>::end();
#endif
#ifndef BETAVERSION
template int hkArrayBase<bhkEntityListener *>::getCapacity() const;
#endif
template int hkArrayBase<hkpEntity *>::getCapacity() const;
#ifndef BETAVERSION
template int hkArrayBase<bhkEntityListener *>::getSize() const;
#endif
template int hkArrayBase<hkpEntity *>::getSize() const;
template hkBool hkArrayBase<hkpEntity *>::isEmpty() const;
#ifndef BETAVERSION
template void hkArray<bhkEntityListener *, hkContainerHeapAllocator>::pushBack(bhkEntityListener *const &);
#endif
template hkBool hkLocalArray<hkpEntity *>::wasReallocated() const;
#endif
