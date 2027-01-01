// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchLOS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template void AllocateSufficient<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &, unsigned int);
template void ArrayReverse<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &, unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::ConstructItems<BSFastNavmeshEdgeHandle const &>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle const &);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetPathToNode<BSTArrayHeapAllocator>(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> const *, BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &);
template void Reverse<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &);
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::Search<BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &, bool);
template NiPoint3 const & BSTArray<NiPoint3, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Add(BSFastNavmeshEdgeHandle const &);
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
