// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureEscort.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureCleanUpContext;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingActorAttributes;

#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

template bool BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator==<PathingRequest, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const &) const;
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=(PathingRequest *);
template bool BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator==(PathingRequest const *) const;
template bool BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=(PathingRequest const *) const;
template PathingRequest * BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequest * BSTSmartPointerIntrusiveRefCount<PathingRequest>::Acquire(PathingRequest *);
template PathingRequest * BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequest>::Release(PathingRequest *);

#ifdef BETAVERSION
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingRequest const *) const;
#endif
