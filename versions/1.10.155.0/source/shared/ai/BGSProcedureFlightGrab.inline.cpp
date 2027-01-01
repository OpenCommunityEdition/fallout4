// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlightGrab.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;
class __declspec(dllexport) PathingRequestFlyAction;
class __declspec(dllexport) PathingRequestFly;

#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"

template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFly>(BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyAction>(BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFly *);
template BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyAction *);
template BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount>();
template PathingRequestFly * BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyAction * BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFly * BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Acquire(PathingRequestFly *);
template PathingRequestFlyAction * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Acquire(PathingRequestFlyAction *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Release(PathingRequestFly *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Release(PathingRequestFlyAction *);
