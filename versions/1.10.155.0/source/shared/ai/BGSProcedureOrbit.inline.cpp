// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureOrbit.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"

template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyOrbit>(BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyOrbit *);
template BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount>();
template PathingRequestFlyOrbit * BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFly & BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyOrbit * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Acquire(PathingRequestFlyOrbit *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Release(PathingRequestFlyOrbit *);
