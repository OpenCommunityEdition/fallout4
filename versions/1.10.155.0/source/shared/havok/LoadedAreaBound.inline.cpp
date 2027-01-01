// The inline functions and templates of headers that the original's compiler wrote out for LoadedAreaBound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpBodyQualityId;
class __declspec(dllexport) hknpScaledConvexShape;
class __declspec(dllexport) LoadedAreaBound;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) Actor;
class __declspec(dllexport) bhkRagdollPenetrationUtil;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hkVector4fComparison;
struct __declspec(dllexport) hknpEvent;
class __declspec(dllexport) hkAabb;
struct __declspec(dllexport) hknpEventHandlerInput;
class __declspec(dllexport) hkVector4f;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/havok/loadedareabound.h"
#include "shared/misc/gridcell.h"
#ifdef BETAVERSION
#include "havok/common/base/math/matrix/hktransformf.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (hknpBodyId const &, hknpBodyId const &)>(void (&)(hknpBodyId const &, hknpBodyId const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, unsigned int, hknpBodyId const &, hknpBodyId const &, BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(hknpBodyId const &, hknpBodyId const &, BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bhkNPCollisionObject **& std::_Rechecked<bhkNPCollisionObject **, bhkNPCollisionObject **>(bhkNPCollisionObject **&, bhkNPCollisionObject **);
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::append<hknpBodyId>(hkArrayBase<hknpBodyId> const &);
template void hkArrayUtil::constructWithArray<hknpBodyId>(hknpBodyId *, int, hknpBodyId const *, hkTrait::TraitBool<0>);
template BSTTuple<hknpBodyId, hknpBodyId> && std::move<BSTTuple<hknpBodyId, hknpBodyId> &>(BSTTuple<hknpBodyId, hknpBodyId> &);
template BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTScatterTable<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, hknpBodyId const &, hknpBodyId const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<hknpBodyId, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::BSTSetKeyValuePolicy(hknpBodyId const &, hknpBodyId const &);
template BSTTuple<hknpBodyId, hknpBodyId>::BSTTuple(BSTTuple<hknpBodyId, hknpBodyId> &&);
template BSTTuple<hknpBodyId, hknpBodyId>::BSTTuple(hknpBodyId const &, hknpBodyId const &);
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::hkHandle(int);
template hkRefPtr<hknpConvexShape const>::hkRefPtr();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::~BSTArray();
template BSTScatterTable<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::~BSTSetKeyValuePolicy();
template hkRefPtr<hknpConvexShape const>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template void hkRefPtr<hknpConvexShape const>::operator=(hknpConvexShape const *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(hknpBodyId const &);
template hkBool hkEnum<hknpTriggerEvent::Status, unsigned char>::operator==(hknpTriggerEvent::Status) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTTuple<hknpBodyId, hknpBodyId> & BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hknpBodyId & hkArrayBase<hknpBodyId>::operator[](int);
template hknpBody & hkArrayBase<hknpBody>::operator[](int);
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template unsigned int BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::Add(BSTTuple<hknpBodyId, hknpBodyId> &&);
template bool BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(hknpBodyId const &);
template unsigned int BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, hknpBodyId const &, hknpBodyId const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *);
template void BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const *);
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(hknpBodyId const &, hknpBodyId const &);
template hknpBodyId const & BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>::QKey() const;
template hknpBodyId const & BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::QKey() const;
template unsigned int BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template hknpBodyId const & BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>::QValue() const;
template hknpBodyId const & BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(hknpBodyId const &, hknpBodyId const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>::SetValue(hknpBodyId const &);
template void BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::SetValue(hknpBodyId const &);
template hkResult hkArrayBase<hknpBodyId>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::append(hknpBodyId const *, int);
template hknpBodyId const * hkArrayBase<hknpBodyId>::begin() const;
template struct Emit<hknpBodyId (hknpBodyManager::BodyIterator::*)() const, &hknpBodyManager::BodyIterator::getBodyId>;
template void hkRefPtr<hknpConvexShape const>::setAndDontIncrementRefCount(hknpConvexShape const *);
template hknpConvexShape const * hkRefPtr<hknpConvexShape const>::val() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const *, unsigned int);
template struct Emit<hknpBody & (hknpWorld::*)(hknpBodyId), &hknpWorld::accessBody>;
template struct Emit<const hkTransformf & (hknpWorld::*)(hknpBodyId) const, &hknpWorld::getBodyTransform>;
template struct Emit<unsigned int (hknpWorld::*)(hknpBodyId) const, &hknpWorld::isBodyAdded>;
#endif
