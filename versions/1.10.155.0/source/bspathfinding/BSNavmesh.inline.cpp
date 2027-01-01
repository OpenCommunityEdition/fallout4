// The inline functions and templates of headers that the original's compiler wrote out for BSNavmesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
struct __declspec(dllexport) BSNavmeshGrid;
struct __declspec(dllexport) BSNavmeshTriangle;
#endif

#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshedge.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bsnavmeshgrid.h"
#include "bspathfinding/bsnavmeshportal.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bssystem/bstsmartpointer.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add<unsigned short>(unsigned short);
template unsigned int AddUnique<unsigned short, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator> &, unsigned short const &);
template unsigned int AddUnique<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> &, BSNavmeshClosedDoorInfo const &);
template void AllocateSufficient<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, unsigned int);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshEdge const &>(unsigned int, unsigned int, BSNavmeshEdge const &);
template void BSTArray<int, BSScrapArrayAllocator>::ConstructItems<unsigned short>(unsigned int, unsigned int, unsigned short);
template unsigned int Find<BSNavmeshClosedDoorInfo, ArrayEqualFunctor<BSNavmeshClosedDoorInfo, BSNavmeshClosedDoorInfo>, BSTArrayHeapAllocator, BSNavmeshClosedDoorInfo>(BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> const &, BSNavmeshClosedDoorInfo const &, unsigned int, ArrayEqualFunctor<BSNavmeshClosedDoorInfo, BSNavmeshClosedDoorInfo> const &);
template unsigned int Find<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator, BSNavmeshClosedDoorInfo>(BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> const &, BSNavmeshClosedDoorInfo const &);
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, unsigned short const &, unsigned short const &, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned short const &, unsigned short const &, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSPathingStreamRead::Read<BSTArray<unsigned short, BSTArrayHeapAllocator>>(BSTArray<unsigned short, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> &);
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, unsigned short const &, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned short const &, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned short const &, unsigned short const &, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSPathingStreamWrite::Write<BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>>(BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> const &);
template BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>();
template BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>();
template BSTBTree<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTDefaultScrapScatterTable<unsigned short, unsigned int>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned int, BSTDefaultScrapScatterTable<unsigned short, unsigned int>>>::BSTHashMapBase(unsigned int);
template BSTScrapHashMap<unsigned short, unsigned int>::BSTScrapHashMap(unsigned int);
template BSTScrapSet<unsigned short>::BSTScrapSet<unsigned short>();
template BSTSetKeyValuePolicy<unsigned short, unsigned short>::BSTSetKeyValuePolicy(unsigned short const &, unsigned short const &);
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<unsigned short>::Entry::Entry(BSTScrapSet<unsigned short>::Entry const &);
template BSTScrapSet<unsigned short>::Entry::Entry();
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::~BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::~BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::~BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::~BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>();
template BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::~BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>();
template BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::~BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>();
template BSTBTree<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTDefaultScrapScatterTable<unsigned short, unsigned int>::~BSTDefaultScrapScatterTable<unsigned short, unsigned int>();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned int, BSTDefaultScrapScatterTable<unsigned short, unsigned int>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned int, BSTDefaultScrapScatterTable<unsigned short, unsigned int>>>();
template BSTScrapHashMap<unsigned short, unsigned int>::~BSTScrapHashMap<unsigned short, unsigned int>();
template BSTScrapSet<unsigned short>::~BSTScrapSet<unsigned short>();
template BSTSetKeyValuePolicy<unsigned short, unsigned short>::~BSTSetKeyValuePolicy<unsigned short, unsigned short>();
template BSTScrapSet<unsigned short>::Entry::~Entry();
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &&);
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(unsigned short const &);
template BSTScrapSet<unsigned short>::Entry const & BSTScrapSet<unsigned short>::Entry::operator=(BSTScrapSet<unsigned short>::Entry const &);
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(unsigned short const &);
template BSNavmeshClosedDoorInfo const & BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshEdge & BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshTriangleDoorPortal const & BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshWaypoint const & BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshCoverEdge const & BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSNavmeshClosedDoorInfo, BSNavmeshClosedDoorInfo>::operator()(BSNavmeshClosedDoorInfo const &, BSNavmeshClosedDoorInfo const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned short const &, unsigned short const &);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned short const &);
template unsigned int BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>::Add(BSNavmeshEdge const &);
template unsigned int BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::Add();
template bool BSTScrapSet<unsigned short>::AddElement(unsigned short const &);
template unsigned int BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTArray<int, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template BSNavmeshTriangleDoorPortal const & BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSNavmeshCoverEdge const & BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTScrapSet<unsigned short>::GetIsElement(unsigned short const &) const;
template void BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(unsigned short const &) const;
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(unsigned short const &) const;
template unsigned short const & BSTSetKeyValuePolicy<unsigned short, unsigned short>::QKey() const;
template unsigned short const & BSTScrapSet<unsigned short>::Entry::QKey() const;
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned short const & BSTSetKeyValuePolicy<unsigned short, unsigned short>::QValue() const;
template unsigned short const & BSTScrapSet<unsigned short>::Entry::QValue() const;
template bool BSPathingStream::Trait<BSNavmeshEdgeExtraInfo>::Read(BSPathingStreamRead &, BSNavmeshEdgeExtraInfo &);
template bool BSPathingStream::Trait<BSNavmeshTriangle>::Read(BSPathingStreamRead &, BSNavmeshTriangle &);
template bool BSPathingStream::Trait<BSNavmeshTriangleDoorPortal>::Read(BSPathingStreamRead &, BSNavmeshTriangleDoorPortal &);
template bool BSPathingStream::Trait<BSNavmeshVertex>::Read(BSPathingStreamRead &, BSNavmeshVertex &);
template bool BSPathingStream::Trait<BSTArray<unsigned short, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<unsigned short, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSNavmeshCoverEdge>::Read(BSPathingStreamRead &, BSNavmeshCoverEdge &);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTScrapSet<unsigned short>::Entry::Set(unsigned short const &, unsigned short const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(unsigned short const &, unsigned short const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned int, BSTDefaultScrapScatterTable<unsigned short, unsigned int>>>::SetAt(unsigned short const &, unsigned int const &);
template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(unsigned short const &, unsigned short const &);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template bool BSTArray<int, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTSetKeyValuePolicy<unsigned short, unsigned short>::SetValue(unsigned short const &);
template void BSTScrapSet<unsigned short>::Entry::SetValue(unsigned short const &);
template bool BSPathingStream::Trait<BSNavmeshEdgeExtraInfo>::Write(BSPathingStreamWrite &, BSNavmeshEdgeExtraInfo const &);
template bool BSPathingStream::Trait<BSNavmeshTriangle>::Write(BSPathingStreamWrite &, BSNavmeshTriangle const &);
template bool BSPathingStream::Trait<BSNavmeshTriangleDoorPortal>::Write(BSPathingStreamWrite &, BSNavmeshTriangleDoorPortal const &);
template bool BSPathingStream::Trait<BSNavmeshVertex>::Write(BSPathingStreamWrite &, BSNavmeshVertex const &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSNavmeshCoverEdge>::Write(BSPathingStreamWrite &, BSNavmeshCoverEdge const &);
#endif
