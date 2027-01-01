// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptDelayFunctor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(GameScript::DelayFunctor *);
template bool BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator==(GameScript::DelayFunctor const *) const;
template bool BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator!=(GameScript::DelayFunctor const *) const;
template GameScript::DelayFunctor * BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template GameScript::DelayFunctor * BSTSmartPointerIntrusiveRefCount<GameScript::DelayFunctor>::Acquire(GameScript::DelayFunctor *);
template void BSTSmartPointerIntrusiveRefCount<GameScript::DelayFunctor>::Release(GameScript::DelayFunctor *);
