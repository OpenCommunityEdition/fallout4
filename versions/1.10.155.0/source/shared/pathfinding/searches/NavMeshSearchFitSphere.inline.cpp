// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchFitSphere.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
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
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bssystem/bstsmartpointer.h"

template AStarNode<BSFastNavmeshTriLocation, void *> * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSFastNavmeshTriLocation>(BSFastNavmeshTriLocation const &);
template void AllocateSufficient<void *, BSTArrayHeapAllocator>(BSTArray<void *, BSTArrayHeapAllocator> &, unsigned int);
template void AllocateSufficient<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, unsigned int);
template void ArrayReverse<void *, BSTArrayHeapAllocator>(BSTArray<void *, BSTArrayHeapAllocator> &, unsigned int, unsigned int);
template void ArrayReverse<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node **, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::ConstructItems<AStarNode<BSFastNavmeshTriLocation, void *> *const &>(unsigned int, unsigned int, AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template void BSTArray<void *, BSTArrayHeapAllocator>::ConstructItems<void *const &>(unsigned int, unsigned int, void *const &);
template void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructItems<BSFastNavmeshTriLocation const &>(unsigned int, unsigned int, BSFastNavmeshTriLocation const &);
template void AStarSearch<BSFastNavmeshTriLocation, void *, 3>::GetPathToNode<BSTArrayHeapAllocator>(AStarNode<BSFastNavmeshTriLocation, void *> const *, BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, BSTArray<void *, BSTArrayHeapAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntry<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *&, unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void Reverse<void *, BSTArrayHeapAllocator>(BSTArray<void *, BSTArrayHeapAllocator> &);
template void Reverse<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Search<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node const *, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &);
template bool AStarSearch<BSFastNavmeshTriLocation, void *, 3>::Search<BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, BSTArray<void *, BSTArrayHeapAllocator> &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SearchAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template AStarNode<BSFastNavmeshTriLocation, void *>::AStarNode(BSFastNavmeshTriLocation const &);
template AStarNode<BSFastNavmeshTriLocation, void *>::AStarNode<BSFastNavmeshTriLocation, void *>();
template AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512>::AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512>();
template AStarQueue<BSFastNavmeshTriLocation, void *>::AStarQueue<BSFastNavmeshTriLocation, void *>();
template AStarSearch<BSFastNavmeshTriLocation, void *, 3>::AStarSearch<BSFastNavmeshTriLocation, void *, 3>();
template BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>();
template BSTArray<void *, BSTArrayHeapAllocator>::BSTArray<void *, BSTArrayHeapAllocator>();
template BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>();
template BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>();
template BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>();
template BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, void *> *, 3>::BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, void *> *, 3>();
template BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *>::BSTTuple(BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *> const &);
template BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *>::BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *>();
template CopyConstructNodeHelper<BSFastNavmeshTriLocation, void *>::CopyConstructNodeHelper(AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512> &, BSFastNavmeshTriLocation const &);
template DefaultConstructNodeHelper<BSFastNavmeshTriLocation, void *>::DefaultConstructNodeHelper(AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512> &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::ExtractValueFunctor(AStarNode<BSFastNavmeshTriLocation, void *> *&);
template AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::MapEntry(AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry const &);
template AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::MapEntry();
template BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Page **&);
template AStarNode<BSFastNavmeshTriLocation, void *>::~AStarNode<BSFastNavmeshTriLocation, void *>();
template AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512>::~AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512>();
template AStarQueue<BSFastNavmeshTriLocation, void *>::~AStarQueue<BSFastNavmeshTriLocation, void *>();
template AStarSearch<BSFastNavmeshTriLocation, void *, 3>::~AStarSearch<BSFastNavmeshTriLocation, void *, 3>();
template BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::~BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>();
template BSTArray<void *, BSTArrayHeapAllocator>::~BSTArray<void *, BSTArrayHeapAllocator>();
template BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::~BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>();
template BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>();
template BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>();
template BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, void *> *, 3>::~BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, void *> *, 3>();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::operator=(AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const & BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry const & AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::operator=(AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry const &);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator=(AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template AStarNode<BSFastNavmeshTriLocation, void *> *& BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::operator()(AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator()(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template unsigned int BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::Add(AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template unsigned int BSTArray<void *, BSTArrayHeapAllocator>::Add(void *const &);
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::Add(BSFastNavmeshTriLocation const &);
template void AStarQueue<BSFastNavmeshTriLocation, void *>::AddNode(AStarNode<BSFastNavmeshTriLocation, void *> *);
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarSearch<BSFastNavmeshTriLocation, void *, 3>::AddStartNode(unsigned __int64, BSFastNavmeshTriLocation const &, float);
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarSearch<BSFastNavmeshTriLocation, void *, 3>::AddStartNode(unsigned __int64, BSFastNavmeshTriLocation const &, float, float);
template unsigned int BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<void *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int);
template AStarNode<BSFastNavmeshTriLocation, void *> * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Allocate();
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512>::AllocateNode(BSFastNavmeshTriLocation const &);
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarNodeHeap<BSFastNavmeshTriLocation, void *, 512>::AllocateNode();
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarSearch<BSFastNavmeshTriLocation, void *, 3>::BuildNodePath();
template bool AStarSearch<BSFastNavmeshTriLocation, void *, 3>::BuildPathStep();
template bool AStarSearch<BSFastNavmeshTriLocation, void *, 3>::CheckSearchTimer() const;
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<void *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearImpl(bool);
template AStarNode<BSFastNavmeshTriLocation, void *> * CopyConstructNodeHelper<BSFastNavmeshTriLocation, void *>::Create() const;
template AStarNode<BSFastNavmeshTriLocation, void *> * DefaultConstructNodeHelper<BSFastNavmeshTriLocation, void *>::Create() const;
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, bool);
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, void *> *, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<void *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::GetAt(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *&) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *&) const;
template unsigned int AStarQueue<BSFastNavmeshTriLocation, void *>::GetBucketForNode(AStarNode<BSFastNavmeshTriLocation, void *> *);
template BSFastNavmeshTriLocation & BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::GetLast();
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, void *, 3>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<BSFastNavmeshTriLocation, void *> *&);
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, void *, 3>::GetOrCreateAStarNode(unsigned __int64, float, BSFastNavmeshTriLocation const &, AStarNode<BSFastNavmeshTriLocation, void *> *&);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::MoveToNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NewNode();
template char const * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Page const *);
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarQueue<BSFastNavmeshTriLocation, void *>::PopFront();
template unsigned int BSTArray<void *, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::QAllocSize() const;
template float AStarNode<BSFastNavmeshTriLocation, void *>::QCost() const;
template bool BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template float AStarNode<BSFastNavmeshTriLocation, void *>::QFitness() const;
template float AStarNode<BSFastNavmeshTriLocation, void *>::QHeuristic() const;
template unsigned __int64 AStarNode<BSFastNavmeshTriLocation, void *>::QKey() const;
template unsigned __int64 AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::QKey() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSFastNavmeshTriLocation & AStarNode<BSFastNavmeshTriLocation, void *>::QNodeData();
template BSFastNavmeshTriLocation const & AStarNode<BSFastNavmeshTriLocation, void *>::QNodeData() const;
template void *const & AStarNode<BSFastNavmeshTriLocation, void *>::QParentLink() const;
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarNode<BSFastNavmeshTriLocation, void *>::QParentNode() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QRightEntryNode(unsigned int) const;
template bool AStarSearch<BSFastNavmeshTriLocation, void *, 3>::QSearchFinished() const;
template bool AStarSearch<BSFastNavmeshTriLocation, void *, 3>::QSearchStarted() const;
template AStarNode<BSFastNavmeshTriLocation, void *> * AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::QValue() const;
template void BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void AStarQueue<BSFastNavmeshTriLocation, void *>::RemoveNode(AStarNode<BSFastNavmeshTriLocation, void *> *);
template void * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, void *>, BSTObjectArenaHeapAlloc, 512>::Reserve();
template void BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *>::Set(BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *> const &);
template void AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::Set(unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *);
template bool BSTArray<void *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::SetAt(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *const &);
template void AStarNode<BSFastNavmeshTriLocation, void *>::SetCost(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template void AStarNode<BSFastNavmeshTriLocation, void *>::SetHeuristic(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarQueue<BSFastNavmeshTriLocation, void *>::SetMaxFitness(float);
template void AStarSearch<BSFastNavmeshTriLocation, void *, 3>::SetMaxFitness(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry::SetValue(AStarNode<BSFastNavmeshTriLocation, void *> *);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ShiftRight(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<void *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, void *> *, AStarSearch<BSFastNavmeshTriLocation, void *, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, void *> *const &);
#endif
