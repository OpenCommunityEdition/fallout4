// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureSleep.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestFlyLand;

#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"

template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>(BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyLand *);
template BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>();
template PathingRequestFlyLand * BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyLand * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Acquire(PathingRequestFlyLand *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Release(PathingRequestFlyLand *);
