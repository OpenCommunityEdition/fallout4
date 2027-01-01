// The inline functions and templates of headers that the original's compiler wrote out for BSPathSmootherPOV.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathsmootherpov.h"
#include "bspathfinding/bspathsmootherpov.local.h"
#include "bspathfinding/bspathsmootherpovdata.h"
#include "bspathfinding/istaticavoidnodemanager.h"

template unsigned int BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::Add<AngleSinCos, AngleSinCos, ANGLE_DIRECTION>(AngleSinCos, AngleSinCos, ANGLE_DIRECTION);
template unsigned int AddUnique<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &, BSFastNavmeshEdgeHandle const &);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(BSPathSmootherPOVNode const &);
template void AllocateSufficient<BSPathSmootherPOVLink, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<BSPathSmootherPOVNode, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator> &, unsigned int);
template unsigned int ArrayPartitionRecursive<AngleSinCosArc, int (AngleSinCosArc const &, AngleSinCosArc const &), BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator> &, int (&)(AngleSinCosArc const &, AngleSinCosArc const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<AngleSinCosArc, int (AngleSinCosArc const &, AngleSinCosArc const &), BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator> &, int (&)(AngleSinCosArc const &, AngleSinCosArc const &), unsigned int, unsigned int);
template void ArrayReverse<BSPathSmootherPOVLink, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator> &, unsigned int, unsigned int);
template void ArrayReverse<BSPathSmootherPOVNode, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator> &, unsigned int, unsigned int);
template void ClearArray<BSPathSmootherPOV, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator> &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node **, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::ConstructItems<BSPathSmootherPOV *const &>(unsigned int, unsigned int, BSPathSmootherPOV *const &);
template void BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::ConstructItems<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &>(unsigned int, unsigned int, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template void BSTArray<BSNavmesh *, BSScrapArrayAllocator>::ConstructItems<BSNavmesh *const &>(unsigned int, unsigned int, BSNavmesh *const &);
template void BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::ConstructItems<BSPathSmootherPOVLink const &>(unsigned int, unsigned int, BSPathSmootherPOVLink const &);
template void BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::ConstructItems<BSPathSmootherPOVNode const &>(unsigned int, unsigned int, BSPathSmootherPOVNode const &);
template void BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::ConstructItems<AngleSinCos, AngleSinCos, ANGLE_DIRECTION>(unsigned int, unsigned int, AngleSinCos, AngleSinCos, ANGLE_DIRECTION);
template unsigned int Find<BSNavmesh *, ArrayEqualFunctor<BSNavmesh *, BSNavmesh *>, BSScrapArrayAllocator, BSNavmesh *>(BSTArray<BSNavmesh *, BSScrapArrayAllocator> const &, BSNavmesh *const &, unsigned int, ArrayEqualFunctor<BSNavmesh *, BSNavmesh *> const &);
template unsigned int Find<BSNavmesh *, BSScrapArrayAllocator, BSNavmesh *>(BSTArray<BSNavmesh *, BSScrapArrayAllocator> const &, BSNavmesh *const &);
template unsigned int Find<BSFastNavmeshEdgeHandle, ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle>, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> const &, BSFastNavmeshEdgeHandle const &, unsigned int, ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle> const &);
template unsigned int Find<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> const &, BSFastNavmeshEdgeHandle const &);
template BSContainer::ForEachResult BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSPathSmootherPOV>>(BSContainer::ArrayElementDeleter<BSPathSmootherPOV> &);
template CREATE_ASTARNODE_RESULT AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::GetOrCreateAStarNode<CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>>(unsigned __int64, float, CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink> const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *&);
template void AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::GetPathToNode<BSScrapArrayAllocator>(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> const *, BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator> &, BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntry<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *&, unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void QuickSort<AngleSinCosArc, int (AngleSinCosArc const &, AngleSinCosArc const &), BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator> &, int (&)(AngleSinCosArc const &, AngleSinCosArc const &));
template void Reverse<BSPathSmootherPOVLink, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator> &);
template void Reverse<BSPathSmootherPOVNode, BSScrapArrayAllocator>(BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Search<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node const *, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SearchAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AStarNode(BSPathSmootherPOVNode const &);
template AStarNodeHeap<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 512>::AStarNodeHeap();
template AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AStarQueue();
template AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AStarSearch();
template BSContainer::ArrayElementDeleter<BSPathSmootherPOV>::ArrayElementDeleter();
template BSScrapArray<BSPathSmootherPOV *>::BSScrapArray();
template BSScrapArray<BSNavmesh *>::BSScrapArray(unsigned int);
template BSScrapArray<AngleSinCosArc>::BSScrapArray(unsigned int);
template BSScrapArray<BSFastNavmeshEdgeLocation>::BSScrapArray();
template BSScrapArray<BSPathSmootherPOVLink>::BSScrapArray(unsigned int);
template BSScrapArray<BSPathSmootherPOVNode>::BSScrapArray(unsigned int);
template BSScrapArray<PathEdgeVert>::BSScrapArray(unsigned int);
template BSScrapArray<StaticAvoidNode>::BSScrapArray(unsigned int);
template BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::BSTArray();
template BSTArray<BSNavmesh *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::BSTArray();
