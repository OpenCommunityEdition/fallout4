// The inline functions and templates of headers that the original's compiler wrote out for BGSFootstepSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSFootstep;

#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsfootstep.h"
#include "shared/tesforms/gameplay/bgsfootstepset.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::ConstructItems<BGSFootstep *const &>(unsigned int, unsigned int, BGSFootstep *const &);
template bool TESForm::InitItemT<BGSFootstep>(BGSFootstep *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSFootstep, TESForm::DefaultFormIDResolver<BGSFootstep>>(BGSFootstep *&, unsigned int &, TESForm *);
template BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::BSTArray<BGSFootstep *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSFootstep *>::BSTArrayConstIterator(BGSFootstep *const *);
template BSTArrayIterator<BGSFootstep *>::BSTArrayIterator(BGSFootstep **);
template ConcreteFormFactory<BGSFootstepSet, 115>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::~BSTArray<BGSFootstep *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSFootstep *>::~BSTArrayConstIterator<BGSFootstep *>();
template BSTArrayIterator<BGSFootstep *>::~BSTArrayIterator<BGSFootstep *>();
template ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory<BGSFootstepSet, 115>();
template ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>::~ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>();
template bool BSTArrayConstIterator<BGSFootstep *>::operator!=(BSTArrayConstIterator<BGSFootstep *> const &) const;
template BGSFootstep *const & BSTArrayConstIterator<BGSFootstep *>::operator*() const;
template BGSFootstep *& BSTArrayIterator<BGSFootstep *>::operator*() const;
template BSTArrayConstIterator<BGSFootstep *> & BSTArrayConstIterator<BGSFootstep *>::operator++();
template BSTArrayIterator<BGSFootstep *> & BSTArrayIterator<BGSFootstep *>::operator++();
template BGSFootstep * TESForm::DefaultFormIDResolver<BGSFootstep>::operator()(unsigned int &);
template unsigned int BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::Add(BGSFootstep *const &);
template unsigned int BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<BGSFootstepSet, 115>::Create();
template void BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSFootstepSet, 115>::GetFormID() const;
template char const * ConcreteFormFactory<BGSFootstepSet, 115>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSFootstepSet, 115, 74, 6>::GetObjectType() const;
template bool BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::Swap(BSTArray<BGSFootstep *, BSTArrayHeapAllocator> &);
template BSTArrayIterator<BGSFootstep *> BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSFootstep *> BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSFootstep *> BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSFootstep *> BSTArray<BGSFootstep *, BSTArrayHeapAllocator>::end() const;
