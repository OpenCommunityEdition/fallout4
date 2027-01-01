// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderCommonRequests.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuildercommonrequests.local.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestrotate.h"
#include "shared/pathfinding/searches/pathingrequeststopmoving.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestRotate, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestStopMoving, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterPathBuilderFactory<PathingRequest, PathBuilderPathingRequest>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestStopMoving, PathBuilderStopMovingPath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTSmartPointer<PathingRequestRotate, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestRotate *);
template BSTSmartPointer<PathingRequestStopMoving, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestStopMoving *);
template AutoRegisterPathBuilderFactory<PathingRequest, PathBuilderPathingRequest>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestStopMoving, PathBuilderStopMovingPath>::~AutoRegisterPathBuilderFactory();
template BSTSmartPointer<PathingRequestRotate, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequestStopMoving, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestRotate * BSTSmartPointerIntrusiveRefCount<PathingRequestRotate>::Acquire(PathingRequestRotate *);
template PathingRequestStopMoving * BSTSmartPointerIntrusiveRefCount<PathingRequestStopMoving>::Acquire(PathingRequestStopMoving *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestRotate>::Release(PathingRequestRotate *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestStopMoving>::Release(PathingRequestStopMoving *);
