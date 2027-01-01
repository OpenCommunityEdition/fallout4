// The inline functions and templates of headers that the original's compiler wrote out for Pathfind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"

template BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::operator=<PathingCell>(BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>::operator==<BSNavmesh, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Add<BSNavmeshInfo *>(BSNavmeshInfo *);
template unsigned int BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::Add<BSNavmeshInfo *>(BSNavmeshInfo *);
template unsigned int BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::Add<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>(unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>);
template unsigned int BSCRC32::CRC<PathingCellInfo>(PathingCellInfo const &, unsigned int);
template unsigned int BSCRC32::CRC<PathingCellInfo>(PathingCellInfo const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> *, unsigned int, PathingCellInfo const &, BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<float, BSScrapArrayAllocator>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::ConstructItems<ParentSpaceNode const &>(unsigned int, unsigned int, ParentSpaceNode const &);
template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::ConstructItems<TeleportLink const &>(unsigned int, unsigned int, TeleportLink const &);
template void BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::ConstructItems<PathingCoverLocation const &>(unsigned int, unsigned int, PathingCoverLocation const &);
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::ConstructItems<BSNavmeshInfo *>(unsigned int, unsigned int, BSNavmeshInfo *);
template void BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshInfo *>(unsigned int, unsigned int, BSNavmeshInfo *);
template void BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::ConstructItems<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>(unsigned int, unsigned int, unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>);
template unsigned int Find<BSNavmeshInfo const *, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *>, BSTArrayHeapAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator> const &, BSNavmeshInfo const *const &, unsigned int, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *> const &);
template unsigned int Find<BSNavmeshInfo const *, BSTArrayHeapAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator> const &, BSNavmeshInfo const *const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>, BSTObjectArenaScrapAlloc, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, 32>(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> const &, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, 32>(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> const &, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>(BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> const *, unsigned int, PathingCellInfo const &, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<PathingCellInfo>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (PathingCellInfo const &, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(PathingCellInfo const &, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> const &), bool);
template unsigned int SortedFind<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &);
template unsigned int SortedInsert<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &, BSNavmeshInfo const *const &);
template BSNavmeshInfo const *&& std::move<BSNavmeshInfo const *&>(BSNavmeshInfo const *&);
template BSScrapArray<float>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSNavmeshInfo const *>::BSScrapArray<BSNavmeshInfo const *>();
template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray<BSFastNavmeshEdgeHandle>();
template BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>();
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> *);
template BSTDefaultScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable(unsigned int);
template BSTScatterTable<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
