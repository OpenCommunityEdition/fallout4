// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequest>(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlee>(BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> const &);

#ifdef BETAVERSION
template BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlee *);
#endif
