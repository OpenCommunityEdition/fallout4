// The inline functions and templates of headers that the original's compiler wrote out for NavMesh_LoadSave.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/pathfinding/navmesh/navmesh.h"

template unsigned int AddUnique<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, unsigned short const &);
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template unsigned int Find<unsigned short, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &)>(void (&)(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &), bool);
template void QuickSort<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &);
template BSScrapArray<unsigned short>::BSScrapArray<unsigned short>();
template BSTArray<unsigned short, BSScrapArrayAllocator>::BSTArray<unsigned short, BSScrapArrayAllocator>();
template BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>();
template BSTArray<unsigned short, BSScrapArrayAllocator>::~BSTArray<unsigned short, BSScrapArrayAllocator>();
template BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::~BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>();
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>();
template unsigned short & BSTArray<unsigned short, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned short const & BSTArray<unsigned short, BSScrapArrayAllocator>::operator[](unsigned int) const;
template NavMeshWarningData & BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTArray<unsigned short, BSTArrayHeapAllocator> *const &);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
