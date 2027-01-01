// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderSafeStraightLine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuildersafestraightline.local.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

template AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTSmartPointer<PathingRequestSafeStraightLine, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestSafeStraightLine *);
template AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::~AutoRegisterPathBuilderFactory();
template PathingRequestSafeStraightLine * BSTSmartPointerIntrusiveRefCount<PathingRequestSafeStraightLine>::Acquire(PathingRequestSafeStraightLine *);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestSafeStraightLine, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
