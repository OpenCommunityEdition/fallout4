// The inline functions and templates of headers that the original's compiler wrote out for CombatPathBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshEdgeLocation;
struct __declspec(dllexport) BSFastNavmeshTriLocation;
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) BSPathingAvoidNode;
class __declspec(dllexport) BSPathingRequest;

#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarqueue.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bspathfinding/movementmessage.h"
#endif

template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &);
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator><BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<BSNavmeshInfo const *>(BSNavmeshInfo const *);
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>(BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node **, BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor &, bool);
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshEdgeLocation const &>(unsigned int, unsigned int, BSNavmeshEdgeLocation const &);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<BSNavmeshInfo const *>(unsigned int, unsigned int, BSNavmeshInfo const *);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>(unsigned int, unsigned int, BSNavmeshInfo const *, NiPoint3, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>);
template unsigned int CombatEventUtilities::GetEventID<CombatPathTeleportEvent const>();
template bool CombatEventSource::IsEventRegistered<CombatPathTeleportEvent const>() const;
template bool CombatEventSource::Notify<CombatPathTeleportEvent>(CombatPathTeleportEvent const &);
template bool CombatEventSource::NotifyInternal<CombatPathTeleportEvent const>(CombatPathTeleportEvent const &);
template void QuickSort<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &);
template unsigned int SortedFind<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray();
template BSScrapArray<BSNavmeshEdgeLocation>::BSScrapArray();
template BSScrapArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSScrapArray<BSPathingNode>::BSScrapArray();
template BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPathingNode, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPathingNode, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSNavmeshEdgeLocation>::BSTArrayConstIterator(BSNavmeshEdgeLocation const *);
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPathingNode, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSNavmeshEdgeLocation>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template bool BSTArrayConstIterator<BSNavmeshEdgeLocation>::operator!=(BSTArrayConstIterator<BSNavmeshEdgeLocation> const &) const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSNavmeshEdgeLocation & BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template BSNavmeshEdgeLocation & BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template void CombatDelegate<void (CombatPathTeleportEvent const &)>::operator()(CombatPathTeleportEvent const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::NoOpFunctor::operator()(unsigned __int64 const &, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *const &);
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
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *, bool);
template void BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSPathingAvoidNode const & BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSPathingNode const & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetFirst() const;
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::GetLast() const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetLast() const;
template BSPathingNode & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::GetLast();
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned __int64 AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry::QKey() const;
template BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node * BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::QLeftEntryNode(unsigned int) const;
template AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> * AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry::QValue() const;
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>);
template BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, AStarNode<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> *, AStarSearch<BSNavmeshInfo const *, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, 22>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::Node *);
template bool BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshEdgeLocation> BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSNavmeshEdgeLocation> BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::CopyTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::CopyTo<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
#endif
