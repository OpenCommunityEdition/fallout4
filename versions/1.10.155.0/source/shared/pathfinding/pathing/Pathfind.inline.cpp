// The inline functions and templates of headers that the original's compiler wrote out for Pathfind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSFastNavmeshTriLocation;
struct __declspec(dllexport) PathingCellInfo;
class __declspec(dllexport) BSPathingCellManager;
class __declspec(dllexport) PathingCoverLocation;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) PathingRequestCover;
class __declspec(dllexport) BSNavmeshBounds;
class __declspec(dllexport) NavMeshSearchSLPoint;
class __declspec(dllexport) PathingRequestClosePoint;
class __declspec(dllexport) BGSWorldLocation;
class __declspec(dllexport) BSNavmeshCoverEdge;
class __declspec(dllexport) BSPathing;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingGoal;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshbounds.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingcellmanager.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/navmesh/navmesharray.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/pathfinding/pathing/pathfind.local.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/pathing/pathingspace.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/pathfinding/searches/navmeshsearchslpoint.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#ifdef BETAVERSION
#include "shared/pathfinding/navmesh/navmesh.h"
#endif

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathfindingTemporary<PathingRequest> *);
template BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathfindingTemporary<PathingRequestClosePoint> *);
template BSTSmartPointer<PathingRequestSafeStraightLine, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathfindingTemporary<PathingRequestSafeStraightLine> *);
template BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingCell>(BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add<NiPoint3 const &, float, float>(NiPoint3 const &, float, float);
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Add<BSNavmeshInfo *>(BSNavmeshInfo *);
template unsigned int BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::Add<BSNavmeshInfo *>(BSNavmeshInfo *);
template unsigned int BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::Add<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>(unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>);
template unsigned int BSCRC32::CRC<PathingCellInfo>(PathingCellInfo const &, unsigned int);
template unsigned int BSCRC32::CRC<PathingCellInfo>(PathingCellInfo const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, PathingCellInfo const &, BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<float, BSScrapArrayAllocator>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::ConstructItems<ParentSpaceNode const &>(unsigned int, unsigned int, ParentSpaceNode const &);
template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::ConstructItems<TeleportLink const &>(unsigned int, unsigned int, TeleportLink const &);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<NiPoint3 const &, float, float>(unsigned int, unsigned int, NiPoint3 const &, float, float);
template void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::ConstructItems<PathingCoverLocation const &>(unsigned int, unsigned int, PathingCoverLocation const &);
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::ConstructItems<BSNavmeshInfo *>(unsigned int, unsigned int, BSNavmeshInfo *);
template void BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshInfo *>(unsigned int, unsigned int, BSNavmeshInfo *);
template void BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::ConstructItems<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>(unsigned int, unsigned int, unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>);
template unsigned int Find<BSNavmeshInfo const *, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *>, BSTArrayHeapAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator> const &, BSNavmeshInfo const *const &, unsigned int, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *> const &);
template unsigned int Find<BSNavmeshInfo const *, BSTArrayHeapAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator> const &, BSNavmeshInfo const *const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSTObjectArenaScrapAlloc, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, 32>(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, 32>(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int FindFirstGreaterEqualSorted<BSNavmeshInfo const *, ArrayQuickSortFunctor<BSNavmeshInfo const *>, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &, ArrayQuickSortFunctor<BSNavmeshInfo const *> const &);
template unsigned int FindFirstGreaterEqualSorted<BSNavmeshInfo const *, ArrayQuickSortFunctor<BSNavmeshInfo const *>, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &, ArrayQuickSortFunctor<BSNavmeshInfo const *> const &, bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedFind<BSNavmeshInfo const *, ArrayQuickSortFunctor<BSNavmeshInfo const *>, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &, ArrayQuickSortFunctor<BSNavmeshInfo const *> const &);
template unsigned int SortedFind<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &);
template unsigned int SortedInsert<BSNavmeshInfo const *, ArrayQuickSortFunctor<BSNavmeshInfo const *>, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &, BSNavmeshInfo const *const &, ArrayQuickSortFunctor<BSNavmeshInfo const *> const &);
template unsigned int SortedInsert<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &, BSNavmeshInfo const *const &);
template BSNavmeshInfo const *&& std::move<BSNavmeshInfo const *&>(BSNavmeshInfo const *&);
template BSPathfindingTemporary<BSPathingSolution>::BSPathfindingTemporary();
template BSPathfindingTemporary<PathingRequest>::BSPathfindingTemporary();
template BSPathfindingTemporary<PathingRequestClosePoint>::BSPathfindingTemporary();
template BSPathfindingTemporary<PathingRequestSafeStraightLine>::BSPathfindingTemporary();
template BSScrapArray<float>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSNavmeshInfo const *>::BSScrapArray();
template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray();
template BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable(unsigned int);
template BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase(unsigned int);
template BSTScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableDefaultHashPolicy<PathingCellInfo>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableDefaultKVStorage<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::BSTScatterTableDefaultKVStorage(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTSingletonExplicit<BSPathingCellManager>::BSTSingletonExplicit();
template BSTSingletonSDM<Pathing, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<Pathing>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::BSTTuple(unsigned __int64 const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSScrapArrayAllocator>>::NonDeletedWrapper(FetchNavmeshInfo<BSScrapArrayAllocator> &);
template NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSTArrayHeapAllocator>>::NonDeletedWrapper(FetchNavmeshInfo<BSTArrayHeapAllocator> &);
template NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>>::NonDeletedWrapper(FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>> &);
template NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>>>::NonDeletedWrapper(FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>> &);
template NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::NonDeletedWrapper(FetchNavmeshPtrIntoScrapMap &);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSPathfindingTemporary<BSPathingSolution>::~BSPathfindingTemporary();
template BSPathfindingTemporary<PathingRequest>::~BSPathfindingTemporary();
template BSPathfindingTemporary<PathingRequestClosePoint>::~BSPathfindingTemporary();
template BSPathfindingTemporary<PathingRequestSafeStraightLine>::~BSPathfindingTemporary();
template BSTArray<float, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTEventSink<CellAttachDetachEvent>::~BSTEventSink();
template BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<PathingCellInfo>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonExplicit<BSPathingCellManager>::~BSTSingletonExplicit();
template BSTSingletonSDM<Pathing, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<Pathing>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequestSafeStraightLine, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::~BSTTuple();
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathingCell *);
template BSTSmartPointer<PathingSpace, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingSpace, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathingSpace *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingCell const *) const;
template float & BSTArray<float, BSScrapArrayAllocator>::operator[](unsigned int);
template BSNavmeshInfo const *& BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSNavmeshInfo const *const & BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>> & BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFastNavmeshTriLocation & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PathingCell * BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestCover * BSTSmartPointer<PathingRequestCover, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestSafeStraightLine * BSTSmartPointer<PathingRequestSafeStraightLine, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template PathingRequestSafeStraightLine & BSTSmartPointer<PathingRequestSafeStraightLine, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template int ArrayQuickSortFunctor<BSNavmeshInfo const *>::operator()(BSNavmeshInfo const *const &, BSNavmeshInfo const *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSPathfindingTemporary<BSPathingSolution> * BSTSmartPointerIntrusiveRefCount<BSPathfindingTemporary<BSPathingSolution>>::Acquire(BSPathfindingTemporary<BSPathingSolution> *);
template BSPathfindingTemporary<PathingRequest> * BSTSmartPointerIntrusiveRefCount<BSPathfindingTemporary<PathingRequest>>::Acquire(BSPathfindingTemporary<PathingRequest> *);
template BSPathfindingTemporary<PathingRequestClosePoint> * BSTSmartPointerIntrusiveRefCount<BSPathfindingTemporary<PathingRequestClosePoint>>::Acquire(BSPathfindingTemporary<PathingRequestClosePoint> *);
template BSPathfindingTemporary<PathingRequestSafeStraightLine> * BSTSmartPointerIntrusiveRefCount<BSPathfindingTemporary<PathingRequestSafeStraightLine>>::Acquire(BSPathfindingTemporary<PathingRequestSafeStraightLine> *);
template PathingCell * BSTSmartPointerIntrusiveRefCount<PathingCell>::Acquire(PathingCell *);
template PathingSpace * BSTSmartPointerIntrusiveRefCount<PathingSpace>::Acquire(PathingSpace *);
template unsigned int BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::Add(TESObjectCELL *&&);
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Add(BSNavmeshInfo const *&&);
template unsigned int BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::Add(BSNavmeshInfo const *&&);
template unsigned int BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Add(ParentSpaceNode const &);
template unsigned int BSTArray<TeleportLink, BSTArrayHeapAllocator>::Add(TeleportLink const &);
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Add(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TeleportLink, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<float, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<float, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<float, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template TeleportLink const & BSTArray<TeleportLink, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>>>::GetAt(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> &) const;
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, PathingCellInfo const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> &) const;
template TeleportLink & BSTArray<TeleportLink, BSTArrayHeapAllocator>::GetFirst();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<PathingCellInfo>::Hash(PathingCellInfo const &) const;
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<float, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<float, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<float, BSScrapArrayAllocator>::Insert(unsigned int, float const &);
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Insert(unsigned int, BSNavmeshInfo const *const &);
template bool BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::Insert(unsigned int, PathingCoverLocation const &);
template bool BSTArray<float, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSPathingCellManager & BSTSingletonExplicit<BSPathingCellManager>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::QKey() const;
template PathingCellInfo const & BSTScatterTableDefaultKVStorage<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template PathingCellInfo const & BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableDefaultKVStorage<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::QValue() const;
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableDefaultKVStorage<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::QValue() const;
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSPathingCellManager *& BSTSingletonExplicit<BSPathingCellManager>::QinstancePtr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<IValidateGoalFunctor>::Release(IValidateGoalFunctor *);
template void BSTSmartPointerIntrusiveRefCount<PathingCell>::Release(PathingCell *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestSafeStraightLine>::Release(PathingRequestSafeStraightLine *);
template void BSTSmartPointerIntrusiveRefCount<PathingSpace>::Release(PathingSpace *);
template bool BSTHashMapBase<BSTHashMapTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>>>::Remove(PathingCellInfo const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, PathingCellInfo const &);
template void BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(PathingCellInfo const &);
template void * BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScrapScatterTable<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>>>::SetAt(unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTHashMapBase<BSTHashMapTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>>>::SetAt(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(PathingCellInfo const &, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::SetValue(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableDefaultKVStorage<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>>::SetValue(BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSScrapArrayAllocator>>>(NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSScrapArrayAllocator>> &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSTArrayHeapAllocator>>>(NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSTArrayHeapAllocator>> &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>>>(NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>> &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>>>>(NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>>> &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>>(NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap> &);
template bool BSTSmartPointer<PathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
