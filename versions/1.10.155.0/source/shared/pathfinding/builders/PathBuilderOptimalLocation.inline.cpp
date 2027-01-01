// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderOptimalLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshSearchMaxCost;

#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/navmeshsearchmaxcost.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestOptimalLocation *);
template BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestOptimalLocation * BSTSmartPointerIntrusiveRefCount<PathingRequestOptimalLocation>::Acquire(PathingRequestOptimalLocation *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestOptimalLocation>::Release(PathingRequestOptimalLocation *);
