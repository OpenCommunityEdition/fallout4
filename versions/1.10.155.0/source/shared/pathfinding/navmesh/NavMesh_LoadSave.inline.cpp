// The inline functions and templates of headers that the original's compiler wrote out for NavMesh_LoadSave.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSNavmeshCoverEdge;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/navmesh/navmesh.h"

template unsigned int AddUnique<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, unsigned short const &);
template unsigned int ArrayPartitionRecursive<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<unsigned short> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<unsigned short> const &, unsigned int, unsigned int);
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template unsigned int Find<unsigned short, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &)>(void (&)(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &), bool);
template void QuickSort<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<unsigned short> const &);
template void QuickSort<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &);
template BSScrapArray<unsigned short>::BSScrapArray();
template BSTArray<unsigned short, BSScrapArrayAllocator>::BSTArray();
template BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<unsigned short, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::~BSTArray();
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template unsigned short & BSTArray<unsigned short, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned short const & BSTArray<unsigned short, BSScrapArrayAllocator>::operator[](unsigned int) const;
template NavMeshWarningData & BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::operator[](unsigned int);
template int ArrayQuickSortFunctor<unsigned short>::operator()(unsigned short const &, unsigned short const &) const;
template void BSTArray<unsigned short, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<unsigned short, 2>::Swap(unsigned short *, unsigned short *);
