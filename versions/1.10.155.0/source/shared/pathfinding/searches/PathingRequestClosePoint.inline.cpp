// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestClosePoint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestClosePoint;

#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IValidateGoalFunctor *);
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(IValidateGoalFunctor *);
template bool BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template IValidateGoalFunctor * BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IValidateGoalFunctor * BSTSmartPointerIntrusiveRefCount<IValidateGoalFunctor>::Acquire(IValidateGoalFunctor *);
template BSPathingRequest * BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
