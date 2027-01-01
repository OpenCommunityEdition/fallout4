// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureWander.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestClosePoint;

#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestClosePoint>(BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestClosePoint *);
template BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestClosePoint * BSTSmartPointerIntrusiveRefCount<PathingRequestClosePoint>::Acquire(PathingRequestClosePoint *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestClosePoint>::Release(PathingRequestClosePoint *);
