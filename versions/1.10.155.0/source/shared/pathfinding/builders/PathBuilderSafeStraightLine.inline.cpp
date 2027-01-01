// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderSafeStraightLine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

template BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestSafeStraightLine *);
template PathingRequestSafeStraightLine * BSTSmartPointerIntrusiveRefCount<PathingRequestSafeStraightLine>::Acquire(PathingRequestSafeStraightLine *);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
