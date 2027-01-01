// The inline functions and templates of headers that the original's compiler wrote out for NavMeshInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

template bool BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int AddUnique<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &);
template BSScrapArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::BSScrapArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>();
template BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>();
template BSTSmartPointer<BSPathingDoor const, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPathingDoor const, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingDoor *);
template bool BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingCell const *) const;
template BSNavmeshEdgeExtraInfo const & BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSPathingDoor * BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bool ArrayEqualFunctor<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTSmartPointerIntrusiveRefCount<BSPathingDoor const>::Release(BSPathingDoor const *);
