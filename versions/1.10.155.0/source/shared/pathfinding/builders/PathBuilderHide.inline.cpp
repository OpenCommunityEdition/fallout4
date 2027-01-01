// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderHide.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderhide.local.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"

template AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTSmartPointer<PathingRequestHide, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestHide *);
template AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>::~AutoRegisterPathBuilderFactory();
template BSTSmartPointer<PathingRequestHide, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestHide * BSTSmartPointer<PathingRequestHide, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestHide & BSTSmartPointer<PathingRequestHide, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestHide * BSTSmartPointerIntrusiveRefCount<PathingRequestHide>::Acquire(PathingRequestHide *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestHide>::Release(PathingRequestHide *);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestHide, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
