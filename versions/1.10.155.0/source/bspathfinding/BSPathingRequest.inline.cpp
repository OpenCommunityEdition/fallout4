// The inline functions and templates of headers that the original's compiler wrote out for BSPathingRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/ipathbuilder.h"
#include "bssystem/bstsmartpointer.h"

template BSTSingletonImplicit<NullPathBuilderTracker>::BSTSingletonImplicit<NullPathBuilderTracker>();
template BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingLockData *);
template BSTSingletonImplicit<NullPathBuilderTracker>::~BSTSingletonImplicit<NullPathBuilderTracker>();
template BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>::operator!() const;
