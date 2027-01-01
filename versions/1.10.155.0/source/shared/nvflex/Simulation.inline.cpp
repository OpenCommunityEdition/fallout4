// The inline functions and templates of headers that the original's compiler wrote out for Simulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "sdk/nvidia/include/flex.h"
#include "sdk/nvidia/include/flexext.h"
#include "shared/nvflex/debrisrenderer.h"
#include "shared/nvflex/pinnedarrayallocator.h"
#include "shared/nvflex/utility.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::ConstructItems<FlexExtForceField const &>(unsigned int, unsigned int, FlexExtForceField const &);
template void BSTArray<hknpBodyId, BSTArrayHeapAllocator>::ConstructItems<hknpBodyId const &>(unsigned int, unsigned int, hknpBodyId const &);
template BSTArray<int, BSTArrayHeapAllocator>::BSTArray<int, BSTArrayHeapAllocator>();
template BSTArray<int, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<int, NVFlex::PinnedArrayAllocator>::BSTArray<int, NVFlex::PinnedArrayAllocator>();
template BSTArray<float, NVFlex::PinnedArrayAllocator>::BSTArray<float, NVFlex::PinnedArrayAllocator>();
template BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>::BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>();
template BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>();
template BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>();
template BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>();
template BSTArray<NVFlex::Triangle, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<hknpBodyId, BSTArrayHeapAllocator>::BSTArray<hknpBodyId, BSTArrayHeapAllocator>();
template BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>();
template BSTArray<NiPoint4, BSTArrayHeapAllocator>::BSTArray<NiPoint4, BSTArrayHeapAllocator>();
template BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::BSTArrayAllocatorFunctor(NVFlex::PinnedArrayAllocator *);
template BSTDefaultScatterTable<hknpBodyId, unsigned int>::BSTDefaultScatterTable<hknpBodyId, unsigned int>();
template BSTHashMap<hknpBodyId, unsigned int, BSTDefaultScatterTable>::BSTHashMap<hknpBodyId, unsigned int, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, unsigned int, BSTDefaultScatterTable<hknpBodyId, unsigned int>>>::BSTHashMapBase<BSTHashMapTraits<hknpBodyId, unsigned int, BSTDefaultScatterTable<hknpBodyId, unsigned int>>>();
template BSTScatterTable<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>::BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>();
template BSTScatterTableDefaultHashPolicy<hknpBodyId>::BSTScatterTableDefaultHashPolicy<hknpBodyId>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template NiPointer<NVFlex::DebrisRenderer>::NiPointer<NVFlex::DebrisRenderer>();
template BSTArray<int, BSTArrayHeapAllocator>::~BSTArray<int, BSTArrayHeapAllocator>();
template BSTArray<float, NVFlex::PinnedArrayAllocator>::~BSTArray<float, NVFlex::PinnedArrayAllocator>();
template BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::~BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>();
template BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::~BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>();
template BSTArray<hknpBodyId, BSTArrayHeapAllocator>::~BSTArray<hknpBodyId, BSTArrayHeapAllocator>();
template BSTArray<NiPoint4, BSTArrayHeapAllocator>::~BSTArray<NiPoint4, BSTArrayHeapAllocator>();
template BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::~BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>();
template NiPointer<NVFlex::DebrisRenderer>::~NiPointer<NVFlex::DebrisRenderer>();
template NiPointer<NVFlex::DebrisRenderer> & NiPointer<NVFlex::DebrisRenderer>::operator=(NVFlex::DebrisRenderer *);
template int & BSTArray<int, BSTArrayHeapAllocator>::operator[](unsigned int);
template float & BSTArray<float, NVFlex::PinnedArrayAllocator>::operator[](unsigned int);
template FlexExtForceField & BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::operator[](unsigned int);
template NVFlex::Quaternion & BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPoint3 & BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::operator[](unsigned int);
template NiPoint4 & BSTArray<NiPoint4, BSTArrayHeapAllocator>::operator[](unsigned int);
template NVFlex::DebrisRenderer * NiPointer<NVFlex::DebrisRenderer>::operator->() const;
template NVFlex::DebrisRenderer * NiPointer<NVFlex::DebrisRenderer>::Acquire(NVFlex::DebrisRenderer *);
template unsigned int BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Add(FlexExtForceField const &);
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Add(hknpBodyId const &);
template unsigned int BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Allocate(unsigned int, unsigned int) const;
template void BSTArray<int, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<float, NVFlex::PinnedArrayAllocator>::Clear(bool);
template void BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Clear(bool);
template void BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint4, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<int, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<float, NVFlex::PinnedArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint4, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Deallocate() const;
template void BSTArray<int, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<float, NVFlex::PinnedArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpBodyId, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint4, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<int, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NVFlex::Triangle, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void NiPointer<NVFlex::DebrisRenderer>::Release(NVFlex::DebrisRenderer *);
template bool BSTArray<int, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<float, NVFlex::PinnedArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint4, BSTArrayHeapAllocator>::SetSize(unsigned int);
template struct Emit<bool (hknpBodyManager::BodyIterator::*)() const, &hknpBodyManager::BodyIterator::isValid>;
