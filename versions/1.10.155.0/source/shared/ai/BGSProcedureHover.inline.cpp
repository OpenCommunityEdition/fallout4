// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureHover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingRequest;

#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"

template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyHover>(BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyHover *);
template BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>();
template PathingRequestFlyHover * BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyHover & BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyHover * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyHover>::Acquire(PathingRequestFlyHover *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyHover>::Release(PathingRequestFlyHover *);
