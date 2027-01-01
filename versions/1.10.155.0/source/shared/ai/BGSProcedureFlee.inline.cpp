// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementQueryPathFollowing;
class __declspec(dllexport) PathingRequestFlee;
class __declspec(dllexport) BSPathingLocation;

#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequest>(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlee>(BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlee *);
template BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<BSPathingAvoidNodeArray>::~NiPointer<BSPathingAvoidNodeArray>();
template PathingRequestFlee * BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlee * BSTSmartPointerIntrusiveRefCount<PathingRequestFlee>::Acquire(PathingRequestFlee *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlee>::Release(PathingRequestFlee *);
template void NiPointer<BSPathingAvoidNodeArray>::Release(BSPathingAvoidNodeArray *);
