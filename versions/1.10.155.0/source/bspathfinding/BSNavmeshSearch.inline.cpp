// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshSearch.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/movementdefines.h"

template unsigned int BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>::Add<BSFastNavmeshTriLocation>(BSFastNavmeshTriLocation);
template void AllocateSufficient<BSFastNavmeshTriHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshTriLocation>(unsigned int, unsigned int, BSFastNavmeshTriLocation);
template unsigned int BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>::AddUninitialized();
template BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QAStarNodeMap();
template unsigned int BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::QSize() const;
template unsigned int BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::QSizeImpl() const;
template bool BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::SetMaxFitness(float);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::SetMaxFitness(float);
