// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderOptimalLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshSearchMaxCost;

#include "bscore/bscoremath.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderoptimallocation.local.h"
#include "shared/pathfinding/searches/navmeshsearchmaxcost.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestOptimalLocation *);
template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::~AutoRegisterPathBuilderFactory();
template BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestOptimalLocation * BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestOptimalLocation & BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestOptimalLocation * BSTSmartPointerIntrusiveRefCount<PathingRequestOptimalLocation>::Acquire(PathingRequestOptimalLocation *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestOptimalLocation>::Release(PathingRequestOptimalLocation *);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestOptimalLocation, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
