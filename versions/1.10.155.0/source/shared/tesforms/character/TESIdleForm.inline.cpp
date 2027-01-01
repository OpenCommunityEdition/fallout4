// The inline functions and templates of headers that the original's compiler wrote out for TESIdleForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESIdleForm;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesidleform.h"

template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::BSTArrayConstIterator(IDLE_REPLAY_DELAY const *);
template BSTArrayIterator<IDLE_REPLAY_DELAY>::BSTArrayIterator(IDLE_REPLAY_DELAY *);
template ConcreteFormFactory<TESIdleForm, 81>::ConcreteFormFactory(char const *);
template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::~BSTArrayConstIterator<IDLE_REPLAY_DELAY>();
template BSTArrayIterator<IDLE_REPLAY_DELAY>::~BSTArrayIterator<IDLE_REPLAY_DELAY>();
template ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory<TESIdleForm, 81>();
template bool BSTArrayConstIterator<IDLE_REPLAY_DELAY>::operator!=(BSTArrayConstIterator<IDLE_REPLAY_DELAY> const &) const;
template IDLE_REPLAY_DELAY & BSTArrayIterator<IDLE_REPLAY_DELAY>::operator*() const;
template BSTArrayIterator<IDLE_REPLAY_DELAY> & BSTArrayIterator<IDLE_REPLAY_DELAY>::operator++();
template TESForm * ConcreteFormFactory<TESIdleForm, 81>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESIdleForm, 81>::GetFormID() const;
template char const * ConcreteFormFactory<TESIdleForm, 81>::GetFormName() const;
template BSTArrayIterator<IDLE_REPLAY_DELAY> BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTArrayIterator<IDLE_REPLAY_DELAY> BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::end();
