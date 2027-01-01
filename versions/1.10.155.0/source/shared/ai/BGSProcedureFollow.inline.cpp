// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFollow.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorState;

#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorstate.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

template bool BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingCell, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingCell, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &) const;
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingRequest const *) const;
template bool BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator==(IMovementParameters const *) const;
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingRequest const *) const;
template bool BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator!=(IMovementParameters const *) const;
template IMovementParameters * BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator->() const;
