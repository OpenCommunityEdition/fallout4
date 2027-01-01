// The inline functions and templates of headers that the original's compiler wrote out for PathingSpace.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingspace.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingspace.h"

template BSTSmartPointer<PathingSpace, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingSpace *);
template BSPathingSpace * BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingSpace * BSTSmartPointer<PathingSpace, BSTSmartPointerIntrusiveRefCount>::operator->() const;
