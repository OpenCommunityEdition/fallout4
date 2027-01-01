// The inline functions and templates of headers that the original's compiler wrote out for NavMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshClosedDoorInfo;
struct __declspec(dllexport) BSNavmeshEdgeExtraInfo;
struct __declspec(dllexport) BSNavmeshTriangleDoorPortal;
struct __declspec(dllexport) BSNavmeshTriangleEdgePortal;
class __declspec(dllexport) ExtraNavMeshPortal;
struct __declspec(dllexport) NAVMESH_PORTAL;
struct __declspec(dllexport) NavMeshWarningData;
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) BSNavmesh;
class __declspec(dllexport) BSNavmeshInfo;
class __declspec(dllexport) NavMeshInfo;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshportal.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmesh.local.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfo.h"
#include "shared/pathfinding/pathing/pathingdoor.h"
#include "shared/tesforms/world/tesobjectcell.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSSwap<unsigned short>(unsigned short &, unsigned short &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::ConstructItems<unsigned short const &>(unsigned int, unsigned int, unsigned short const &);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::ConstructItems<unsigned short const &>(unsigned int, unsigned int, unsigned short const &);
template void BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshClosedDoorInfo const &>(unsigned int, unsigned int, BSNavmeshClosedDoorInfo const &);
template void BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshEdgeExtraInfo const &>(unsigned int, unsigned int, BSNavmeshEdgeExtraInfo const &);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshTriangle const &>(unsigned int, unsigned int, BSNavmeshTriangle const &);
template void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshTriangleDoorPortal const &>(unsigned int, unsigned int, BSNavmeshTriangleDoorPortal const &);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshVertex const &>(unsigned int, unsigned int, BSNavmeshVertex const &);
template void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshWaypoint const &>(unsigned int, unsigned int, BSNavmeshWaypoint const &);
template void BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::ConstructItems<BSNavmesh::DisabledLink const &>(unsigned int, unsigned int, BSNavmesh::DisabledLink const &);
template void BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::ConstructItems<NavMeshWarningData const &>(unsigned int, unsigned int, NavMeshWarningData const &);
template void BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSNavmeshObstacleUndoData> const &>(unsigned int, unsigned int, NiPointer<BSNavmeshObstacleUndoData> const &);
template void BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshCoverEdge const &>(unsigned int, unsigned int, BSNavmeshCoverEdge const &);
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::CopyTo<unsigned short, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator> &) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyTo<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>(BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>> &) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyTo<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>> &) const;
template void BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyTo<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>(BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &) const;
template bool BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::CopyTo<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>(BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::CopyTo<BSNavmeshCoverEdge, BSTArrayHeapAllocator>(BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> &) const;
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSTArrayHeapAllocator, unsigned short>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned short const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned int> const &);
template unsigned int Find<unsigned short, BSTArrayHeapAllocator, unsigned short>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned short const &);
template unsigned int Find<unsigned short, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned int const &);
template void BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>> const &) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>> const &) const;
template void BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::ForEach<BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>(BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::ForEachImpl<BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>>(BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, unsigned short const &)>(void (&)(unsigned short const &, unsigned short const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, NiPointer<BSNavmeshObstacleData> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, NiPointer<BSNavmeshObstacleData> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned short && std::move<unsigned short &>(unsigned short &);
template BSTArray<unsigned short, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<unsigned short>::BSTArrayConstIterator(unsigned short const *);
template BSTArrayConstIterator<BSNavmeshClosedDoorInfo>::BSTArrayConstIterator(BSNavmeshClosedDoorInfo const *);
template BSTArrayConstIterator<BSNavmeshEdgeExtraInfo>::BSTArrayConstIterator(BSNavmeshEdgeExtraInfo const *);
template BSTArrayConstIterator<BSNavmeshTriangle>::BSTArrayConstIterator(BSNavmeshTriangle const *);
template BSTArrayConstIterator<BSNavmeshTriangleDoorPortal>::BSTArrayConstIterator(BSNavmeshTriangleDoorPortal const *);
template BSTArrayConstIterator<BSNavmeshVertex>::BSTArrayConstIterator(BSNavmeshVertex const *);
template BSTArrayConstIterator<BSNavmesh::DisabledLink>::BSTArrayConstIterator(BSNavmesh::DisabledLink const *);
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>>::BSTArrayConstIterator(NiPointer<BSNavmeshObstacleUndoData> const *);
template BSTArrayConstIterator<BSNavmeshCoverEdge>::BSTArrayConstIterator(BSNavmeshCoverEdge const *);
template BSTArrayIterator<BSNavmeshVertex>::BSTArrayIterator(BSNavmeshVertex *);
template BSTScatterTableDefaultKVStorage<unsigned short, unsigned short>::BSTScatterTableDefaultKVStorage(unsigned short const &, unsigned short const &);
template BSTScatterTableDefaultKVStorage<unsigned short, NiPointer<BSNavmeshObstacleData>>::BSTScatterTableDefaultKVStorage(unsigned short const &, NiPointer<BSNavmeshObstacleData> const &);
template BSTScatterTableDefaultKVStorage<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, unsigned short const &);
template BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, NiPointer<BSNavmeshObstacleData> const &);
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingDoor *);
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingDoor *);
template ConcreteFormFactory<NavMesh, 76>::ConcreteFormFactory(char const *);
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>> *);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>> *);
template BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues(BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &);
template NiPointer<BSNavmeshObstacleData>::NiPointer(NiPointer<BSNavmeshObstacleData> const &);
template NiPointer<BSNavmeshObstacleUndoData>::NiPointer(NiPointer<BSNavmeshObstacleUndoData> const &);
template NiPointer<BSNavmeshObstacleUndoData>::NiPointer();
template BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::SetForEachConstShimFunctor(BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(unsigned short *);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(TESObjectCELL **, BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<unsigned short>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmeshClosedDoorInfo>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmeshEdgeExtraInfo>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmeshTriangle>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmeshTriangleDoorPortal>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmeshVertex>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmesh::DisabledLink>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSNavmeshCoverEdge>::~BSTArrayConstIterator();
template BSTArrayIterator<BSNavmeshVertex>::~BSTArrayIterator();
template BSTScatterTableDefaultKVStorage<unsigned short, NiPointer<BSNavmeshObstacleData>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory();
template NiPointer<BSNavmeshObstacleData>::~NiPointer();
template NiPointer<BSNavmeshObstacleUndoData>::~NiPointer();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator=(NavMesh *);
template NiPointer<BSNavmeshObstacleData> & NiPointer<BSNavmeshObstacleData>::operator=(NiPointer<BSNavmeshObstacleData> const &);
template NiPointer<BSNavmeshObstacleUndoData> & NiPointer<BSNavmeshObstacleUndoData>::operator=(NiPointer<BSNavmeshObstacleUndoData> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPointer<BSNavmeshObstacleData> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<unsigned short>::operator!=(BSTArrayConstIterator<unsigned short> const &) const;
template bool BSTArrayConstIterator<BSNavmeshClosedDoorInfo>::operator!=(BSTArrayConstIterator<BSNavmeshClosedDoorInfo> const &) const;
template bool BSTArrayConstIterator<BSNavmeshEdgeExtraInfo>::operator!=(BSTArrayConstIterator<BSNavmeshEdgeExtraInfo> const &) const;
template bool BSTArrayConstIterator<BSNavmeshTriangle>::operator!=(BSTArrayConstIterator<BSNavmeshTriangle> const &) const;
template bool BSTArrayConstIterator<BSNavmeshTriangleDoorPortal>::operator!=(BSTArrayConstIterator<BSNavmeshTriangleDoorPortal> const &) const;
template bool BSTArrayConstIterator<BSNavmeshVertex>::operator!=(BSTArrayConstIterator<BSNavmeshVertex> const &) const;
template bool BSTArrayConstIterator<BSNavmesh::DisabledLink>::operator!=(BSTArrayConstIterator<BSNavmesh::DisabledLink> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>>::operator!=(BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>> const &) const;
template bool BSTArrayConstIterator<BSNavmeshCoverEdge>::operator!=(BSTArrayConstIterator<BSNavmeshCoverEdge> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template unsigned short const & BSTArray<unsigned short, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshInfo *& BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshClosedDoorInfo & BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshEdgeExtraInfo & BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshTriangle & BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshTriangleDoorPortal & BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshVertex & BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshWaypoint & BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmesh::DisabledLink & BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSNavmeshObstacleUndoData> & BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshCoverEdge & BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::operator[](unsigned int);
template PathingDoor * BSTSmartPointer<PathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template unsigned short const & BSTArrayConstIterator<unsigned short>::operator*() const;
template BSNavmeshClosedDoorInfo const & BSTArrayConstIterator<BSNavmeshClosedDoorInfo>::operator*() const;
template BSNavmeshEdgeExtraInfo const & BSTArrayConstIterator<BSNavmeshEdgeExtraInfo>::operator*() const;
template BSNavmeshTriangle const & BSTArrayConstIterator<BSNavmeshTriangle>::operator*() const;
template BSNavmeshTriangleDoorPortal const & BSTArrayConstIterator<BSNavmeshTriangleDoorPortal>::operator*() const;
template BSNavmeshVertex const & BSTArrayConstIterator<BSNavmeshVertex>::operator*() const;
template BSNavmeshWaypoint const & BSTArrayConstIterator<BSNavmeshWaypoint>::operator*() const;
template BSNavmesh::DisabledLink const & BSTArrayConstIterator<BSNavmesh::DisabledLink>::operator*() const;
template NiPointer<BSNavmeshObstacleUndoData> const & BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>>::operator*() const;
template BSNavmeshCoverEdge const & BSTArrayConstIterator<BSNavmeshCoverEdge>::operator*() const;
template BSNavmeshVertex & BSTArrayIterator<BSNavmeshVertex>::operator*() const;
template TESObjectCELL *& BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<unsigned short> & BSTArrayConstIterator<unsigned short>::operator++();
template BSTArrayConstIterator<BSNavmeshClosedDoorInfo> & BSTArrayConstIterator<BSNavmeshClosedDoorInfo>::operator++();
template BSTArrayConstIterator<BSNavmeshEdgeExtraInfo> & BSTArrayConstIterator<BSNavmeshEdgeExtraInfo>::operator++();
template BSTArrayConstIterator<BSNavmeshTriangle> & BSTArrayConstIterator<BSNavmeshTriangle>::operator++();
template BSTArrayConstIterator<BSNavmeshTriangleDoorPortal> & BSTArrayConstIterator<BSNavmeshTriangleDoorPortal>::operator++();
template BSTArrayConstIterator<BSNavmeshVertex> & BSTArrayConstIterator<BSNavmeshVertex>::operator++();
template BSTArrayConstIterator<BSNavmeshWaypoint> & BSTArrayConstIterator<BSNavmeshWaypoint>::operator++();
template BSTArrayConstIterator<BSNavmesh::DisabledLink> & BSTArrayConstIterator<BSNavmesh::DisabledLink>::operator++();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>> & BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>>::operator++();
template BSTArrayConstIterator<BSNavmeshCoverEdge> & BSTArrayConstIterator<BSNavmeshCoverEdge>::operator++();
template BSTArrayIterator<BSNavmeshVertex> & BSTArrayIterator<BSNavmeshVertex>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<unsigned short, unsigned short>::operator()(unsigned short const &, unsigned short const &) const;
template bool ArrayEqualFunctor<unsigned short, unsigned int>::operator()(unsigned short const &, unsigned int const &) const;
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::CopyKV<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::operator()(unsigned short const &, unsigned short const &) const;
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::CopyKV<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::operator()(unsigned int const &, unsigned int const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::operator()(unsigned int const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::operator()(unsigned int const &, unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned short const &, unsigned short const &) const;
template BSPathingDoor * BSTSmartPointerIntrusiveRefCount<BSPathingDoor>::Acquire(BSPathingDoor *);
template PathingDoor * BSTSmartPointerIntrusiveRefCount<PathingDoor>::Acquire(PathingDoor *);
template BSNavmeshObstacleData * NiPointer<BSNavmeshObstacleData>::Acquire(BSNavmeshObstacleData *);
template BSNavmeshObstacleUndoData * NiPointer<BSNavmeshObstacleUndoData>::Acquire(BSNavmeshObstacleUndoData *);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::Add(unsigned short const &);
template unsigned int BSTArray<unsigned short, BSTArrayHeapAllocator>::Add(unsigned short const &);
template unsigned int BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::Add(BSNavmeshClosedDoorInfo const &);
template unsigned int BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::Add(BSNavmeshEdgeExtraInfo const &);
template unsigned int BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::Add(BSNavmeshTriangle const &);
template unsigned int BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::Add(BSNavmeshTriangleDoorPortal const &);
template unsigned int BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::Add(BSNavmeshVertex const &);
template unsigned int BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::Add(BSNavmeshWaypoint const &);
template unsigned int BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::Add(BSNavmesh::DisabledLink const &);
template unsigned int BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::Add(NavMeshWarningData const &);
template unsigned int BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::Add(NiPointer<BSNavmeshObstacleUndoData> const &);
template unsigned int BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::Add(BSNavmeshCoverEdge const &);
template unsigned int BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Add(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<unsigned short, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, unsigned short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, NiPointer<BSNavmeshObstacleData> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template ENUM_FORM_ID ConcreteFormFactory<NavMesh, 76>::GetFormID() const;
template char const * ConcreteFormFactory<NavMesh, 76>::GetFormName() const;
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<BSNavmesh * (*)(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template struct Emit<BSPathingDoor * (*)(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, unsigned short const &);
template char const * BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<unsigned short, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::QAllocSize() const;
template BSNavmeshInfoMap & BSTSingletonExplicit<BSNavmeshInfoMap>::QInstance();
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, unsigned short>::QKey() const;
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, NiPointer<BSNavmeshObstacleData>>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, unsigned short>::QValue() const;
template NiPointer<BSNavmeshObstacleData> const & BSTScatterTableDefaultKVStorage<unsigned short, NiPointer<BSNavmeshObstacleData>>::QValue() const;
template BSTArray<unsigned short, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>::QValue() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template NiPointer<BSNavmeshObstacleData> const & BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArray<unsigned short, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSNavmeshInfoMap *& BSTSingletonExplicit<BSNavmeshInfoMap>::QinstancePtr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<PathingDoor>::Release(PathingDoor *);
template void NiPointer<BSNavmeshObstacleData>::Release(BSNavmeshObstacleData *);
template void NiPointer<BSNavmeshObstacleUndoData>::Release(BSNavmeshObstacleUndoData *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::RemoveAt(unsigned short const &, unsigned short &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, unsigned short &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(unsigned short const &, unsigned short &);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void * BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScatterTable<unsigned short, unsigned short>>>::SetAt(unsigned short const &, unsigned short const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable<unsigned short, NiPointer<BSNavmeshObstacleData>>>>::SetAt(unsigned short const &, NiPointer<BSNavmeshObstacleData> const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>>>::SetAt(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, unsigned short const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, NiPointer<BSNavmeshObstacleData> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned short, unsigned short>::SetValue(unsigned short const &);
template void BSTScatterTableDefaultKVStorage<unsigned short, NiPointer<BSNavmeshObstacleData>>::SetValue(NiPointer<BSNavmeshObstacleData> const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>::SetValue(BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned short const &);
template void BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<BSNavmeshObstacleData> const &);
template void BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template BSTArrayConstIterator<unsigned short> BSTArray<unsigned short, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshClosedDoorInfo> BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshEdgeExtraInfo> BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshTriangle> BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshTriangleDoorPortal> BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSNavmeshVertex> BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSNavmeshVertex> BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmesh::DisabledLink> BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>> BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshCoverEdge> BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<unsigned short> BSTArray<unsigned short, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshClosedDoorInfo> BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshEdgeExtraInfo> BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshTriangle> BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshTriangleDoorPortal> BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSNavmeshVertex> BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSNavmeshVertex> BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmesh::DisabledLink> BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleUndoData>> BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshCoverEdge> BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangle, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::CopyTo<BSNavmeshVertex, BSTArrayHeapAllocator>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::CopyTo<BSNavmeshWaypoint, BSTArrayHeapAllocator>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::CopyTo<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>(BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> &) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template bool BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSPathingDoor * BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template TESForm * ConcreteFormFactory<NavMesh, 76>::Create();
#endif
