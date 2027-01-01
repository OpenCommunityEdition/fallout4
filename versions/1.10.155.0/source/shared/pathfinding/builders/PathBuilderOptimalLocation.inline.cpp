// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderOptimalLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshSearchMaxCost;

#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/navmeshsearchmaxcost.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

template BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestOptimalLocation *);
template BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount>();
template PathingRequestOptimalLocation * BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestOptimalLocation & BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestOptimalLocation * BSTSmartPointerIntrusiveRefCount<PathingRequestOptimalLocation>::Acquire(PathingRequestOptimalLocation *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestOptimalLocation>::Release(PathingRequestOptimalLocation *);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
