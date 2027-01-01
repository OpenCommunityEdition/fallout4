// The inline functions and templates of headers that the original's compiler wrote out for Simulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) FlexExtSmoothTimeStepper;
class __declspec(dllexport) NiPoint4;
namespace NVFlex { class __declspec(dllexport) PinnedArrayAllocator; }
namespace NVFlex { struct __declspec(dllexport) Quaternion; }
struct __declspec(dllexport) hknpBodyId;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) hkIntSpaceUtil;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkIntVector;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "sdk/nvidia/include/flex.h"
#include "sdk/nvidia/include/flexext.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/nvflex/collisiongeometrycache.h"
#include "shared/nvflex/debrisrenderer.h"
#include "shared/nvflex/pinnedarrayallocator.h"
#include "shared/nvflex/simulation.h"
#include "shared/nvflex/utility.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Explosion const &>(unsigned int, unsigned int, NVFlex::Simulation::Explosion const &);
template void BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::ConstructItems<FlexExtForceField const &>(unsigned int, unsigned int, FlexExtForceField const &);
template void BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Instance const &>(unsigned int, unsigned int, NVFlex::Simulation::Instance const &);
template void BSTArray<hknpBodyId, BSTArrayHeapAllocator>::ConstructItems<hknpBodyId const &>(unsigned int, unsigned int, hknpBodyId const &);
template void hkIntVector::load<4>(unsigned int const *);
template void hkIntVector::store<2>(unsigned int *) const;
template void hkIntVector::store<4>(unsigned int *) const;
template BSTArray<int, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<int, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<int, NVFlex::PinnedArrayAllocator>::BSTArray();
template BSTArray<float, NVFlex::PinnedArrayAllocator>::BSTArray();
template BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::BSTArray();
template BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::BSTArray();
template BSTArray<NVFlex::Triangle, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<hknpBodyId, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::BSTArray();
template BSTArray<NiPoint4, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::BSTArrayAllocatorFunctor(NVFlex::PinnedArrayAllocator *);
template BSTDefaultScatterTable<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<hknpBodyId, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<hknpBodyId, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, BSTDefaultScatterTable<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, BSTDefaultScatterTable<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, unsigned int, BSTDefaultScatterTable<hknpBodyId, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<hknpBodyId>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template NiPointer<NVFlex::DebrisRenderer>::NiPointer();
template BSTArray<int, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<float, NVFlex::PinnedArrayAllocator>::~BSTArray();
template BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::~BSTArray();
template BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hknpBodyId, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPoint4, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::~BSTArrayAllocatorFunctor();
template NiPointer<NVFlex::DebrisRenderer>::~NiPointer();
template NiPointer<NVFlex::DebrisRenderer> & NiPointer<NVFlex::DebrisRenderer>::operator=(NVFlex::DebrisRenderer *);
template int & BSTArray<int, BSTArrayHeapAllocator>::operator[](unsigned int);
template float & BSTArray<float, NVFlex::PinnedArrayAllocator>::operator[](unsigned int);
template NVFlex::Simulation::Explosion & BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::operator[](unsigned int);
template FlexExtForceField & BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::operator[](unsigned int);
template NVFlex::Simulation::Instance & BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::operator[](unsigned int);
template NVFlex::Quaternion & BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPoint3 & BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::operator[](unsigned int);
template NiPoint4 & BSTArray<NiPoint4, BSTArrayHeapAllocator>::operator[](unsigned int);
template NVFlex::DebrisRenderer * NiPointer<NVFlex::DebrisRenderer>::operator->() const;
template NVFlex::DebrisRenderer * NiPointer<NVFlex::DebrisRenderer>::Acquire(NVFlex::DebrisRenderer *);
template unsigned int BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::Add(NVFlex::Simulation::Explosion const &);
template unsigned int BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Add(FlexExtForceField const &);
template unsigned int BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::Add(NVFlex::Simulation::Instance const &);
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Add(hknpBodyId const &);
template unsigned int BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Allocate(unsigned int, unsigned int) const;
template void BSTArray<int, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<float, NVFlex::PinnedArrayAllocator>::Clear(bool);
template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Clear(bool);
template void BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint4, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<int, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<float, NVFlex::PinnedArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint4, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Deallocate() const;
template void BSTArray<int, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<float, NVFlex::PinnedArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpBodyId, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint4, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<int, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NVFlex::Triangle, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTScatterTableEntry<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<FlexTriangleMesh *, NVFlex::CollisionGeometryCache::CachedShape, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void NiPointer<NVFlex::DebrisRenderer>::Release(NVFlex::DebrisRenderer *);
template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<int, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<float, NVFlex::PinnedArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint4, BSTArrayHeapAllocator>::SetSize(unsigned int);
template struct Emit<const hknpBody & (hknpBodyManager::BodyIterator::*)() const, &hknpBodyManager::BodyIterator::getBody>;
template struct Emit<bool (hknpBodyManager::BodyIterator::*)() const, &hknpBodyManager::BodyIterator::isValid>;
template struct Emit<void (hknpBodyManager::BodyIterator::*)(), &hknpBodyManager::BodyIterator::next>;

#ifdef BETAVERSION
template struct Emit<hknpBodyManager::BodyIterator (hknpWorld::*)() const, &hknpWorld::getBodyIterator>;
#endif
