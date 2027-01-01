// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchMaxCost.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"

template BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>();
template BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::~BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>();
template void AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::Clear();
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::Clear(bool);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::ClearSearchData();
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QBestAStarNode() const;
