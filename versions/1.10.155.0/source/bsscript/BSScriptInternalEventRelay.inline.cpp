// The inline functions and templates of headers that the original's compiler wrote out for BSScriptInternalEventRelay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoreutils.h"
#include "bsscript/bsscriptinternaleventrelay.h"
#include "bsscript/bsscriptinternaleventrelay.local.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Internal::EventRelay::TargetList *);
template BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSScript::Internal::EventRelay::TargetList *);
template bool BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Internal::EventRelay::TargetList const *) const;
template bool BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Internal::EventRelay::TargetList const *) const;
template BSScript::Internal::EventRelay::TargetList * BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::Internal::EventRelay::TargetList * BSTSmartPointerIntrusiveRefCount<BSScript::Internal::EventRelay::TargetList>::Acquire(BSScript::Internal::EventRelay::TargetList *);
template struct Emit<bool (BSScript::Internal::EventRelay::SaveRelayFunctor::*)() const, &BSScript::Internal::EventRelay::SaveRelayFunctor::QSuccess>;
