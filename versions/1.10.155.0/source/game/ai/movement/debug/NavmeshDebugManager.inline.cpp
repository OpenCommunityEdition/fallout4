// The inline functions and templates of headers that the original's compiler wrote out for NavmeshDebugManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) PathingSpace;
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingspace.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/debug/navmeshdebugmanager.h"
#include "game/ai/movement/debug/navmeshdebugmanager.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/pathfinding/pathing/pathingspace.h"
#endif

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSNavmeshInfo const *const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSNavmeshInfo const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSNavmeshInfo const *const &, unsigned int const &)>(void (&)(BSNavmeshInfo const *const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSNavmeshInfo const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSNavmeshInfo const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSScrapArray<NavmeshInfoCollection>::BSScrapArray();
template BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::BSTArray();
template BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, unsigned int, BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>>>::BSTHashMapBase();
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, unsigned int>::BSTScatterTableDefaultKVStorage(BSNavmeshInfo const *const &, unsigned int const &);
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSNavmeshInfo const *const &, unsigned int const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSNavmeshInfo const *, unsigned int>::BSTScrapHashMap();
template BSTSingletonSDM<NavmeshDebugManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<NavmeshDebugManager, BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingDoor const *);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSNavmeshInfo const **, BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(Connection *, BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(DoorConnection *, BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::~BSTArray();
template BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, unsigned int, BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>>>::~BSTHashMapBase();
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSNavmeshInfo const *, unsigned int>::~BSTScrapHashMap();
template BSTSingletonSDM<NavmeshDebugManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<NavmeshDebugManager, BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>::~BSTSingletonSDMOpStaticBuffer();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTSmartPointer<BSPathingSpace, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template NavmeshInfoCollection & BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::operator[](unsigned int);
template Connection * BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template DoorConnection * BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BSPathingDoor const & BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSNavmeshInfo const *& BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template Connection & BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template DoorConnection & BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSPathingDoor const * BSTSmartPointerIntrusiveRefCount<BSPathingDoor const>::Acquire(BSPathingDoor const *);
template unsigned int BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::Add();
template unsigned int BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Add(BSNavmeshInfo const *&&);
template unsigned int BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSNavmeshInfo const *const &, unsigned int const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, unsigned int, BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>>>::GetAt(BSNavmeshInfo const *const &, unsigned int &) const;
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSNavmeshInfo const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSNavmeshInfo const *const &, unsigned int &) const;
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSNavmeshInfo const *const &, unsigned int const &);
template char const * BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSNavmeshInfo const *const * BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template Connection const * BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Page const *);
template DoorConnection const * BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, unsigned int, BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>>>::QContainsKey(BSNavmeshInfo const *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSNavmeshInfo const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSNavmeshInfo const *const &) const;
template bool BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSNavmeshInfo const *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, unsigned int>::QKey() const;
template BSNavmeshInfo const *const & BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, unsigned int, BSTDefaultScrapScatterTable<BSNavmeshInfo const *, unsigned int>>>::SetAt(BSNavmeshInfo const *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSNavmeshInfo const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSNavmeshInfo const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTArray<NavmeshInfoCollection, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<NavmeshInfoCollection, 192>::Swap(NavmeshInfoCollection *, NavmeshInfoCollection *);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(BSNavmeshInfoMap::IRecursiveVisitor *p) { p->BSNavmeshInfoMap::IRecursiveVisitor::~IRecursiveVisitor(); }
#endif
#pragma inline_depth()
