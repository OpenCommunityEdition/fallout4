// The inline functions and templates of headers that the original's compiler wrote out for BSPathSmootherPOV.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) AngleSinCosArc;
struct __declspec(dllexport) BSFastNavmeshVertHandle;
struct __declspec(dllexport) BSPathSmootherPOVNode;
struct __declspec(dllexport) Segment;
struct __declspec(dllexport) Sphere;
struct __declspec(dllexport) BSPathSmootherPOV;
struct __declspec(dllexport) AngleSinCos;

#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathsmootherpov.h"
#include "bspathfinding/bspathsmootherpov.local.h"
#include "bspathfinding/bspathsmootherpovdata.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "bspathfinding/movementdefines.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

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
template BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<PathEdgeVert, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSPathSmootherPOV *>::BSTArrayConstIterator(BSPathSmootherPOV *const *);
template BSTArrayIterator<BSPathSmootherPOV *>::BSTArrayIterator(BSPathSmootherPOV **);
template BSTBTree<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTree();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::BSTHashMapBase();
template BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena();
template BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, 12>::BSTSmallArray();
template BSTTuple<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *>::BSTTuple(BSTTuple<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *> const &);
template BSTTuple<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *>::BSTTuple();
template CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::CopyConstructNodeHelper(AStarNodeHeap<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 512> &, BSPathSmootherPOVNode const &);
template NiPointer<BSPathingAvoidNodeArray>::NiPointer(NiPointer<BSPathingAvoidNodeArray> const &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::ExtractValueFunctor(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *&);
template AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::MapEntry(AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry const &);
template AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::MapEntry();
template BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Page **&);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::~AStarNode();
template AStarNodeHeap<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 512>::~AStarNodeHeap();
template AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::~AStarQueue();
template AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::~AStarSearch();
template BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::~BSTArray();
template BSTArray<BSNavmesh *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<PathEdgeVert, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPathSmootherPOV *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPathSmootherPOV *>::~BSTArrayIterator();
template BSTBTree<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTree();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::~BSTHashMapBase();
template BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena();
template BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, 12>::~BSTSmallArray();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::operator=(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const & BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry const & AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::operator=(AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry const &);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator=(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template bool BSTArrayConstIterator<BSPathSmootherPOV *>::operator!=(BSTArrayConstIterator<BSPathSmootherPOV *> const &) const;
template BSPathSmootherPOV *& BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPathSmootherPOV *const & BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *& BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int);
template BSNavmesh *const & BSTArray<BSNavmesh *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template AngleSinCosArc & BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeLocation const & BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSPathSmootherPOVLink const & BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSPathSmootherPOVNode const & BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::operator[](unsigned int) const;
template PathEdgeVert const & BSTArray<PathEdgeVert, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSPathSmootherPOV *& BSTArrayIterator<BSPathSmootherPOV *>::operator*() const;
template BSTArrayIterator<BSPathSmootherPOV *> & BSTArrayIterator<BSPathSmootherPOV *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSPathSmootherPOV>::operator()(BSPathSmootherPOV *);
template bool ArrayEqualFunctor<BSNavmesh *, BSNavmesh *>::operator()(BSNavmesh *const &, BSNavmesh *const &) const;
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::operator()(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator()(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template unsigned int BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::Add(BSPathSmootherPOV *const &);
template unsigned int BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::Add(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template unsigned int BSTArray<BSNavmesh *, BSScrapArrayAllocator>::Add(BSNavmesh *const &);
template unsigned int BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::Add(BSPathSmootherPOVLink const &);
template unsigned int BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::Add(BSPathSmootherPOVNode const &);
template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AddNode(unsigned __int64, BSPathSmootherPOVNode const &, float, float);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AddStartNode(unsigned __int64, BSPathSmootherPOVNode const &, float);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AddStartNode(unsigned __int64, BSPathSmootherPOVNode const &, float, float);
template unsigned int BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::AddUninitialized();
template unsigned int BSTArray<BSNavmesh *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<PathEdgeVert, BSScrapArrayAllocator>::AddUninitialized();
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarNodeHeap<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 512>::AllocateNode(BSPathSmootherPOVNode const &);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath();
template void AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildPathStart();
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildPathStep();
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::CheckSearchTimer() const;
template void BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::Clear(bool);
template void BSTArray<BSNavmesh *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<PathEdgeVert, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearImpl(bool);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::Create() const;
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, bool);
template void BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmesh *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PathEdgeVert, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::GetAt(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *&) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *&) const;
template unsigned int AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::GetBucketForNode(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *);
template BSFastNavmeshEdgeLocation & BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::GetFirst();
template BSPathSmootherPOVLink const & BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::GetFirst() const;
template BSNavmesh *& BSTArray<BSNavmesh *, BSScrapArrayAllocator>::GetLast();
template BSPathSmootherPOVLink const & BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::GetLast() const;
template PathEdgeVert & BSTArray<PathEdgeVert, BSScrapArrayAllocator>::GetLast();
template CREATE_ASTARNODE_RESULT AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::GetOrCreateAStarNode(unsigned __int64, float, BSPathSmootherPOVNode const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *&);
template bool BSTArray<BSNavmesh *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<PathEdgeVert, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::MoveToNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NewNode();
template char const * BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Page const *);
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();
template unsigned int BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::QAllocSize() const;
template float AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QCost() const;
template bool BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template float AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QFitness() const;
template float AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QHeuristic() const;
template bool BSTSingletonExplicit<IStaticAvoidNodeManager>::QInitialized();
template unsigned __int64 AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::QKey() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSPathSmootherPOVNode const & AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QNodeData() const;
template BSPathSmootherPOVLink & AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QParentLink();
template BSPathSmootherPOVLink const & AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QParentLink() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QRightEntryNode(unsigned int) const;
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::QSearchFinished() const;
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::QSearchStarted() const;
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::QValue() const;
template void BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::RemoveNode(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *);
template void * BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Reserve();
template void BSTTuple<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *>::Set(BSTTuple<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *> const &);
template void AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::Set(unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *);
template bool BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::SetAt(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
template void AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::SetCost(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template void AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::SetHeuristic(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry::SetValue(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ShiftRight(BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<AngleSinCosArc, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<AngleSinCosArc, 20>::Swap(AngleSinCosArc *, AngleSinCosArc *);
template void BSTArrayInternal::SwapItems<BSPathSmootherPOVLink, 96>::Swap(BSPathSmootherPOVLink *, BSPathSmootherPOVLink *);
template void BSTArrayInternal::SwapItems<BSPathSmootherPOVNode, 16>::Swap(BSPathSmootherPOVNode *, BSPathSmootherPOVNode *);
template BSTArrayIterator<BSPathSmootherPOV *> BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSPathSmootherPOV *> BSTArray<BSPathSmootherPOV *, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl(unsigned __int64 const &, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *const &);
#endif
