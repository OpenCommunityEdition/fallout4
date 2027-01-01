// The inline functions and templates of headers that the original's compiler wrote out for CombatPathBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshEdgeLocation;
class __declspec(dllexport) CombatPathTeleportEvent;
class __declspec(dllexport) CombatRayCastPath;
struct __declspec(dllexport) ExpiredNavmeshesReadLock;
class __declspec(dllexport) IPathBuilder;
struct __declspec(dllexport) BSFastNavmeshTriLocation;
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) BSVirtualPathingNode;
class __declspec(dllexport) BSPathingAvoidNode;
class __declspec(dllexport) CombatPathingSearchPolicyStandard;
class __declspec(dllexport) CombatNavmeshSearch;
class __declspec(dllexport) BSNavmeshInfoSearch;
class __declspec(dllexport) BSPathingNode;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfosearch.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/ipathbuilder.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathMovementMessageEvent<CombatPathTeleportEvent> *);
template BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray(BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> const &);
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::BSTArray(BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<CombatPathingRequest>(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator><BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<BSNavmeshInfo const *>(BSNavmeshInfo const *);
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>(BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>);
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Add<CombatNavmeshSearchNode>(CombatNavmeshSearchNode);
template unsigned int ArrayPartitionRecursive<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node **, BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshEdgeLocation const &>(unsigned int, unsigned int, BSNavmeshEdgeLocation const &);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<BSNavmeshInfo const *>(unsigned int, unsigned int, BSNavmeshInfo const *);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>(unsigned int, unsigned int, BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructItems<CombatNavmeshSearchNode>(unsigned int, unsigned int, CombatNavmeshSearchNode);
template unsigned int Find<CombatNavmeshSearchNode, ArrayEqualFunctor<CombatNavmeshSearchNode, CombatNavmeshSearchNode>, BSTArrayHeapAllocator, CombatNavmeshSearchNode>(BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> const &, CombatNavmeshSearchNode const &, unsigned int, ArrayEqualFunctor<CombatNavmeshSearchNode, CombatNavmeshSearchNode> const &);
template unsigned int Find<CombatNavmeshSearchNode, BSTArrayHeapAllocator, CombatNavmeshSearchNode>(BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> const &, CombatNavmeshSearchNode const &);
template unsigned int FindFirstGreaterEqualSorted<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &, bool &);
template unsigned int CombatEventUtilities::GetEventID<CombatPathTeleportEvent const>();
template bool CombatEventSource::IsEventRegistered<CombatPathTeleportEvent const>() const;
template bool CombatEventSource::IsRegistered<CombatPathTeleportEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::Notify<CombatPathTeleportEvent>(CombatPathTeleportEvent const &);
template bool CombatEventSource::NotifyInternal<CombatPathTeleportEvent const>(CombatPathTeleportEvent const &);
template void QuickSort<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template void QuickSort<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &);
template unsigned int SortedFind<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int SortedFind<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template AStarNodeHeap<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 512>::AStarNodeHeap();
template AStarQueue<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>::AStarQueue();
template AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AStarSearch();
template BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray();
template BSScrapArray<BSNavmeshEdgeLocation>::BSScrapArray();
template BSScrapArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSScrapArray<BSPathingNode>::BSScrapArray();
template BSTArray<AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPathingNode, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPathingNode, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSNavmeshEdgeLocation>::BSTArrayConstIterator(BSNavmeshEdgeLocation const *);
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTBTree<unsigned __int64, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTree();
template BSTBTreePolicy<unsigned __int64, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSTBTreePolicy<unsigned __int64, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::BSTHashMapBase();
template BSTObjectArena<AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena();
template BSTSmallArray<AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, 3>::BSTSmallArray();
template BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPathingNode, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSNavmeshEdgeLocation>::~BSTArrayConstIterator();
template BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::operator=(CombatNavmeshSearch *);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::operator==(CombatNavmeshSearch const *) const;
template bool BSTArrayConstIterator<BSNavmeshEdgeLocation>::operator!=(BSTArrayConstIterator<BSNavmeshEdgeLocation> const &) const;
template bool BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::operator!=(CombatNavmeshSearch const *) const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSNavmeshEdgeLocation & BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template BSNavmeshEdgeLocation & BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template CombatNavmeshSearchNode const & BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatNavmeshSearch * BSTSmartPointer<CombatNavmeshSearch, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSNavmeshEdgeLocation const & BSTArrayConstIterator<BSNavmeshEdgeLocation>::operator*() const;
template CombatPathingRequest & BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayConstIterator<BSNavmeshEdgeLocation> & BSTArrayConstIterator<BSNavmeshEdgeLocation>::operator++();
template bool ArrayEqualFunctor<CombatNavmeshSearchNode, CombatNavmeshSearchNode>::operator()(CombatNavmeshSearchNode const &, CombatNavmeshSearchNode const &) const;
template int ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void CombatDelegate<void (CombatPathTeleportEvent const &)>::operator()(CombatPathTeleportEvent const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator()(unsigned __int64 const &, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *const &);
template CombatPathMovementMessageEvent<CombatPathTeleportEvent> * BSTSmartPointerIntrusiveRefCount<CombatPathMovementMessageEvent<CombatPathTeleportEvent>>::Acquire(CombatPathMovementMessageEvent<CombatPathTeleportEvent> *);
template CombatNavmeshSearch * BSTSmartPointerIntrusiveRefCount<CombatNavmeshSearch>::Acquire(CombatNavmeshSearch *);
template unsigned int BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::Add(BSNavmeshEdgeLocation const &);
template unsigned int BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::AddUninitialized();
template void AStarQueue<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::Clear();
template void BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>>>::Clear(bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearImpl(bool);
template void AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::ClearSearchData();
template void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::ClearSearchData();
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, bool);
template void BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::GetAStarNode(unsigned __int64);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSPathingAvoidNode const & BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSPathingNode const & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetFirst() const;
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::GetLast() const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetLast() const;
template BSPathingNode & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::GetLast();
template struct Emit<CombatNavmeshSearch * (*)(const BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template unsigned int CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetType() const;
template bool BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void CombatPathMovementMessageEvent<CombatPathTeleportEvent>::ProcessMessage(Actor *) const;
template unsigned int BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned __int64 AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry::QKey() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<const BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> & (CombatNavmeshSearch::*)() const, &CombatNavmeshSearch::QLinkArray>;
template struct Emit<const BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> & (CombatNavmeshSearch::*)() const, &CombatNavmeshSearch::QNodeArray>;
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (CombatPathingRequest::*)() const, &CombatPathingRequest::QUpdatingPath>;
template AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> * AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry::QValue() const;
template struct Emit<const BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> & (CombatNavmeshSearch::*)() const, &CombatNavmeshSearch::QWaypointArray>;
template void BSTSmartPointerIntrusiveRefCount<CombatNavmeshSearch>::Release(CombatNavmeshSearch *);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::SetSearchTime(float);
template bool BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, 8>::Swap(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> *, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshEdgeLocation> BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<CombatNavmeshSearchNode> BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshEdgeLocation> BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<CombatNavmeshSearchNode> BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::CopyTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::CopyTo<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
#endif
