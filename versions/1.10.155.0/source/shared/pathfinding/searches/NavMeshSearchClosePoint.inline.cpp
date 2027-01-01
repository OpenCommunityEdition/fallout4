// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchClosePoint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSFastNavmeshTriLocation;
struct __declspec(dllexport) BSNavmeshFlagFilters;
struct __declspec(dllexport) NavmeshSearchDoorFilter;
struct __declspec(dllexport) BSFastNavmeshTriHandle;
struct __declspec(dllexport) NavmeshSearchTriangleFlagFilter;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSNavmesh;
class __declspec(dllexport) PathingRequestClosePoint;
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) BSPathingActorAttributes;

#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshflagfilters.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshsearchfilters.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSFastNavmeshTriLocation>(BSFastNavmeshTriLocation const &);
template void AllocateSufficient<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<BSFastNavmeshTriLocation, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> &, unsigned int);
template void ArrayReverse<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &, unsigned int, unsigned int);
template void ArrayReverse<BSFastNavmeshTriLocation, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> &, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node **, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::ConstructItems<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &>(unsigned int, unsigned int, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle const &>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle const &);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshTriLocation const &>(unsigned int, unsigned int, BSFastNavmeshTriLocation const &);
template unsigned int Find<BSNavmeshInfo const *, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo *>, BSScrapArrayAllocator, BSNavmeshInfo *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo *const &, unsigned int, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo *> const &);
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode<CopyConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>>(unsigned __int64, float, CopyConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&);
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>>(unsigned __int64, float, DefaultConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetPathToNode<BSScrapArrayAllocator>(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> const *, BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> &, BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntry<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *&, unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSNavmeshInfo const *, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo *>, BSScrapArrayAllocator, BSNavmeshInfo *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo *const &, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo *> const &);
template bool IsInArray<BSNavmeshInfo const *, BSScrapArrayAllocator, BSNavmeshInfo *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo *const &);
template void Reverse<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &);
template void Reverse<BSFastNavmeshTriLocation, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Search<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node const *, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &);
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::Search<BSScrapArrayAllocator>(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> &, BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &, bool);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SearchAtRoot<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor>(unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor &) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::AStarNode(BSFastNavmeshTriLocation const &);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::AStarNode();
template AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512>::AStarNodeHeap();
template AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::AStarQueue();
template AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AStarSearch();
template BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<64> *);
template BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTree();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::BSTHashMapBase();
template BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena();
template BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, 3>::BSTSmallArray();
template BSTSmallArray<BSNavmeshFlagFilters::FlagCosts, 4>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<64>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *>::BSTTuple(BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *> const &);
template BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *>::BSTTuple();
template CopyConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::CopyConstructNodeHelper(AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512> &, BSFastNavmeshTriLocation const &);
template DefaultConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::DefaultConstructNodeHelper(AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512> &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::ExtractValueFunctor(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&);
template AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::MapEntry(AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry const &);
template AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::MapEntry();
template BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Page **&);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::~AStarNode();
template AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512>::~AStarNodeHeap();
template AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::~AStarQueue();
template AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::~AStarSearch();
template BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::~BSTArrayAllocatorFunctor();
template BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTree();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::~BSTHashMapBase();
template BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena();
template BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, 3>::~BSTSmallArray();
template BSTSmallArray<BSNavmeshFlagFilters::FlagCosts, 4>::~BSTSmallArray();
template BSTSmallArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, 32>::~BSTSmallArray();
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::~EntryAccum();
template BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>::operator=(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const & BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry const & AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::operator=(AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry const &);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator=(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *& BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BSNavmeshFlagFilters::FlagCosts & BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int);
template BSNavmeshFlagFilters::FlagCosts const & BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BSPathingAvoidNodeArray>, BSPathingAvoidNodeArray *>;
template BSPathingAvoidNodeArray * NiPointer<BSPathingAvoidNodeArray>::operator->() const;
template PathingRequestClosePoint & BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template bool ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo *>::operator()(BSNavmeshInfo const *const &, BSNavmeshInfo *const &) const;
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ExtractValueFunctor::operator()(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator()(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template BSPathingLockData * BSTSmartPointerIntrusiveRefCount<BSPathingLockData>::Acquire(BSPathingLockData *);
template unsigned int BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::Add(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::Add(BSFastNavmeshEdgeHandle const &);
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Add(BSFastNavmeshTriLocation const &);
template unsigned int BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::Add();
template void AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::AddNode(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AddStartNode(unsigned __int64, BSFastNavmeshTriLocation const &, float);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AddStartNode(unsigned __int64, BSFastNavmeshTriLocation const &, float, float);
template unsigned int BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Allocate(unsigned int, unsigned int) const;
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Allocate();
template bool BSTSmallArrayHeapAllocator<64>::Allocate(unsigned int, unsigned int);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512>::AllocateNode(BSFastNavmeshTriLocation const &);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512>::AllocateNode();
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::BuildNodePath();
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::BuildPathStep();
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::CheckSearchTimer() const;
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template void BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearImpl(bool);
template void BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::ConstructDefaultItems(unsigned int, unsigned int);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * CopyConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::Create() const;
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * DefaultConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::Create() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<256>::Deallocate();
template void BSTSmallArrayHeapAllocator<64>::Deallocate();
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, bool);
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshFlagFilters::FlagCosts, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::GetAt(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&) const;
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&) const;
template unsigned int AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::GetBucketForNode(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *);
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&);
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode(unsigned __int64, float, BSFastNavmeshTriLocation const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *&);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::MoveToNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NewNode();
template char const * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Page const *);
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::PopFront();
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<64>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<256>::QBuffer();
template void * BSTSmallArrayHeapAllocator<64>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<64>::QBuffer() const;
template float AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QCost() const;
template bool BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template float AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QFitness() const;
template float AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QHeuristic() const;
template unsigned __int64 AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::QKey() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSFastNavmeshTriLocation & AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QNodeData();
template BSFastNavmeshTriLocation const & AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QNodeData() const;
template BSFastNavmeshEdgeHandle & AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QParentLink();
template BSFastNavmeshEdgeHandle const & AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QParentLink() const;
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QParentNode() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QRightEntryNode(unsigned int) const;
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QSearchFinished() const;
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QSearchStarted() const;
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<64>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::RemoveNode(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *);
template void * BSTObjectArena<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::Reserve();
template void BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *>::Set(BSTTuple<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *> const &);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::Set(unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::SetAt(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template bool BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::SetAtImpl(unsigned __int64 const &, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *const &);
template void AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::SetCost(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::EntryAccum const &);
template void AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::SetHeuristic(float);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::SetNodeData(BSFastNavmeshTriLocation const &);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry::SetValue(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ShiftRight(BSTBTreePolicy<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSFastNavmeshEdgeHandle, 24>::Swap(BSFastNavmeshEdgeHandle *, BSFastNavmeshEdgeHandle *);
template void BSTArrayInternal::SwapItems<BSFastNavmeshTriLocation, 32>::Swap(BSFastNavmeshTriLocation *, BSFastNavmeshTriLocation *);

#ifdef BETAVERSION
template BSTBTree<unsigned __int64, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QAStarNodeMap();
template unsigned int BSTSmallArrayHeapAllocator<256>::QAllocSize() const;
#endif
