// The inline functions and templates of headers that the original's compiler wrote out for TeleportDoorSearch.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimer;

#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bspathfind.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingdoor.h"
#include "shared/pathfinding/pathing/teleportpath.h"

template AStarNode<ParentSpaceNode, TeleportLink> * BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<ParentSpaceNode>(ParentSpaceNode const &);
template void AllocateSufficient<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> &, unsigned int);
template void AllocateSufficient<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator> &, unsigned int);
template void ArrayReverse<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> &, unsigned int, unsigned int);
template void ArrayReverse<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator> &, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node **, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::ConstructItems<AStarNode<ParentSpaceNode, TeleportLink> *const &>(unsigned int, unsigned int, AStarNode<ParentSpaceNode, TeleportLink> *const &);
template void AStarSearch<ParentSpaceNode, TeleportLink, 1>::GetPathToNode<BSTArrayHeapAllocator>(AStarNode<ParentSpaceNode, TeleportLink> const *, BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> &, BSTArray<TeleportLink, BSTArrayHeapAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntry<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *&, unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void Reverse<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> &);
template void Reverse<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Search<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node const *, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &);
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::Search<BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> &, BSTArray<TeleportLink, BSTArrayHeapAllocator> &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SearchAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template AStarNode<ParentSpaceNode, TeleportLink>::AStarNode(ParentSpaceNode const &);
template AStarNode<ParentSpaceNode, TeleportLink>::AStarNode<ParentSpaceNode, TeleportLink>();
template AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>::AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>();
template AStarQueue<ParentSpaceNode, TeleportLink>::AStarQueue<ParentSpaceNode, TeleportLink>();
template AStarSearch<ParentSpaceNode, TeleportLink, 1>::AStarSearch<ParentSpaceNode, TeleportLink, 1>();
template BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>();
template BSTBTree<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTree<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>();
template BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>();
template BSTSmallArray<AStarNode<ParentSpaceNode, TeleportLink> *, 1>::BSTSmallArray<AStarNode<ParentSpaceNode, TeleportLink> *, 1>();
template BSTTuple<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *>::BSTTuple(BSTTuple<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *> const &);
template BSTTuple<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *>::BSTTuple<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *>();
template CopyConstructNodeHelper<ParentSpaceNode, TeleportLink>::CopyConstructNodeHelper(AStarNodeHeap<ParentSpaceNode, TeleportLink, 512> &, ParentSpaceNode const &);
template DefaultConstructNodeHelper<ParentSpaceNode, TeleportLink>::DefaultConstructNodeHelper(AStarNodeHeap<ParentSpaceNode, TeleportLink, 512> &);
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::ExtractValueFunctor(AStarNode<ParentSpaceNode, TeleportLink> *&);
template AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::MapEntry(AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry const &);
template AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::MapEntry();
template BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Page **&);
template AStarNode<ParentSpaceNode, TeleportLink>::~AStarNode<ParentSpaceNode, TeleportLink>();
template AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>::~AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>();
template AStarQueue<ParentSpaceNode, TeleportLink>::~AStarQueue<ParentSpaceNode, TeleportLink>();
template AStarSearch<ParentSpaceNode, TeleportLink, 1>::~AStarSearch<ParentSpaceNode, TeleportLink, 1>();
template BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::~BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>();
template BSTBTree<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTree<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>();
template BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>();
template BSTSmallArray<AStarNode<ParentSpaceNode, TeleportLink> *, 1>::~BSTSmallArray<AStarNode<ParentSpaceNode, TeleportLink> *, 1>();
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::operator=(AStarNode<ParentSpaceNode, TeleportLink> *const &);
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const & BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry const & AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::operator=(AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry const &);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator=(AStarNode<ParentSpaceNode, TeleportLink> *const &);
template AStarNode<ParentSpaceNode, TeleportLink> *& BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::operator()(AStarNode<ParentSpaceNode, TeleportLink> *const &);
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator()(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *const &);
template BSPathfindingTemporary<PathingDoor> * BSTSmartPointerIntrusiveRefCount<BSPathfindingTemporary<PathingDoor>>::Acquire(BSPathfindingTemporary<PathingDoor> *);
template unsigned int BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::Add(AStarNode<ParentSpaceNode, TeleportLink> *const &);
template void AStarQueue<ParentSpaceNode, TeleportLink>::AddNode(AStarNode<ParentSpaceNode, TeleportLink> *);
template AStarNode<ParentSpaceNode, TeleportLink> * AStarSearch<ParentSpaceNode, TeleportLink, 1>::AddNode(unsigned __int64, ParentSpaceNode const &, float, float);
template AStarNode<ParentSpaceNode, TeleportLink> * AStarSearch<ParentSpaceNode, TeleportLink, 1>::AddStartNode(unsigned __int64, ParentSpaceNode const &, float);
template AStarNode<ParentSpaceNode, TeleportLink> * AStarSearch<ParentSpaceNode, TeleportLink, 1>::AddStartNode(unsigned __int64, ParentSpaceNode const &, float, float);
template unsigned int BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int);
template AStarNode<ParentSpaceNode, TeleportLink> * BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Allocate();
template AStarNode<ParentSpaceNode, TeleportLink> * AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>::AllocateNode(ParentSpaceNode const &);
template AStarNode<ParentSpaceNode, TeleportLink> * AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>::AllocateNode();
template AStarNode<ParentSpaceNode, TeleportLink> * AStarSearch<ParentSpaceNode, TeleportLink, 1>::BuildNodePath();
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::BuildPathStep();
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::CheckSearchTimer() const;
template void BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearImpl(bool);
template AStarNode<ParentSpaceNode, TeleportLink> * CopyConstructNodeHelper<ParentSpaceNode, TeleportLink>::Create() const;
template AStarNode<ParentSpaceNode, TeleportLink> * DefaultConstructNodeHelper<ParentSpaceNode, TeleportLink>::Create() const;
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, bool);
template void BSTArray<AStarNode<ParentSpaceNode, TeleportLink> *, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::GetAt(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *&) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *&) const;
template unsigned int AStarQueue<ParentSpaceNode, TeleportLink>::GetBucketForNode(AStarNode<ParentSpaceNode, TeleportLink> *);
template CREATE_ASTARNODE_RESULT AStarSearch<ParentSpaceNode, TeleportLink, 1>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<ParentSpaceNode, TeleportLink> *&);
template CREATE_ASTARNODE_RESULT AStarSearch<ParentSpaceNode, TeleportLink, 1>::GetOrCreateAStarNode(unsigned __int64, float, ParentSpaceNode const &, AStarNode<ParentSpaceNode, TeleportLink> *&);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::MoveToNode(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NewNode();
template char const * BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Page const *);
template AStarNode<ParentSpaceNode, TeleportLink> * AStarQueue<ParentSpaceNode, TeleportLink>::PopFront();
template unsigned int BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<TeleportLink, BSTArrayHeapAllocator>::QAllocSize() const;
template float AStarNode<ParentSpaceNode, TeleportLink>::QCost() const;
template bool BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template float AStarNode<ParentSpaceNode, TeleportLink>::QFitness() const;
template float AStarNode<ParentSpaceNode, TeleportLink>::QHeuristic() const;
template unsigned __int64 AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::QKey() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QLeftEntryNode(unsigned int) const;
template ParentSpaceNode & AStarNode<ParentSpaceNode, TeleportLink>::QNodeData();
template ParentSpaceNode const & AStarNode<ParentSpaceNode, TeleportLink>::QNodeData() const;
template TeleportLink & AStarNode<ParentSpaceNode, TeleportLink>::QParentLink();
template TeleportLink const & AStarNode<ParentSpaceNode, TeleportLink>::QParentLink() const;
template AStarNode<ParentSpaceNode, TeleportLink> * AStarNode<ParentSpaceNode, TeleportLink>::QParentNode() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QRightEntryNode(unsigned int) const;
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::QSearchFinished() const;
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::QSearchStarted() const;
template AStarNode<ParentSpaceNode, TeleportLink> * AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::QValue() const;
template void BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void AStarQueue<ParentSpaceNode, TeleportLink>::RemoveNode(AStarNode<ParentSpaceNode, TeleportLink> *);
template void * BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>::Reserve();
template void BSTTuple<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *>::Set(BSTTuple<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *> const &);
template void AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::Set(unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::SetAt(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *const &);
template void AStarNode<ParentSpaceNode, TeleportLink>::SetCost(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template void AStarNode<ParentSpaceNode, TeleportLink>::SetHeuristic(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry::SetValue(AStarNode<ParentSpaceNode, TeleportLink> *);
template void BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ShiftRight(BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode, TeleportLink> *, AStarSearch<ParentSpaceNode, TeleportLink, 1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl(unsigned __int64 const &, AStarNode<ParentSpaceNode, TeleportLink> *const &);
#endif
