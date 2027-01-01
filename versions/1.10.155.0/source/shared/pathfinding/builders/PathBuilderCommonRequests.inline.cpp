// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderCommonRequests.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestrotate.h"
#include "shared/pathfinding/searches/pathingrequeststopmoving.h"

template BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestRotate *);
template BSTSmartPointer<PathingRequestStopMoving, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestStopMoving *);
template BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<PathingRequestStopMoving, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestStopMoving, BSTSmartPointerIntrusiveRefCount>();
template PathingRequestRotate * BSTSmartPointerIntrusiveRefCount<PathingRequestRotate>::Acquire(PathingRequestRotate *);
template PathingRequestStopMoving * BSTSmartPointerIntrusiveRefCount<PathingRequestStopMoving>::Acquire(PathingRequestStopMoving *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestRotate>::Release(PathingRequestRotate *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestStopMoving>::Release(PathingRequestStopMoving *);
