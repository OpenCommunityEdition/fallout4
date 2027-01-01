// The inline functions and templates of headers that the original's compiler wrote out for NavmeshDebugManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) PathingSpace;
#endif

#ifdef BETAVERSION
#include "bscore/bstobjectarena.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingspace.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingspace.h"
#endif

#ifdef BETAVERSION
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingDoor const *);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSNavmeshInfo const **, BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTSmartPointer<BSPathingSpace, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSPathingDoor const & BSTSmartPointer<BSPathingDoor const, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSNavmeshInfo const *& BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSPathingDoor const * BSTSmartPointerIntrusiveRefCount<BSPathingDoor const>::Acquire(BSPathingDoor const *);
template unsigned int BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Add(BSNavmeshInfo const *&&);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSNavmeshInfo const *const * BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSNavmeshInfo const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
#endif
