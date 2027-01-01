// The inline functions and templates of headers that the original's compiler wrote out for BGSHeadPart.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSHeadPart;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::ConstructItems<BGSHeadPart *const &>(unsigned int, unsigned int, BGSHeadPart *const &);
template bool BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::CopyTo<BGSHeadPart *, BSTArrayHeapAllocator>(BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> &) const;
template bool TESForm::InitItemT<BGSColorForm>(BGSColorForm *&, unsigned int &);
template BGSHeadPart *&& std::move<BGSHeadPart *&>(BGSHeadPart *&);
template BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSHeadPart *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSHeadPart *> const &);
template BSTArrayIterator<BGSHeadPart *>::BSTArrayIterator(BSTArrayIterator<BGSHeadPart *> const &);
template ConcreteFormFactory<BGSHeadPart, 15>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<BGSHeadPart, 15>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>::~ConcreteObjectFormFactory();
template BSTArrayIterator<BGSHeadPart *> const & BSTArrayIterator<BGSHeadPart *>::operator=(BSTArrayIterator<BGSHeadPart *> const &);
template BGSHeadPart *& BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSHeadPart *const & BSTArrayConstIterator<BGSHeadPart *>::operator*() const;
template BSTArrayConstIterator<BGSHeadPart *> & BSTArrayConstIterator<BGSHeadPart *>::operator++();
template unsigned int BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::Add(BGSHeadPart *const &);
template unsigned int BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template TESForm * ConcreteFormFactory<BGSHeadPart, 15>::Create();
template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSHeadPart, 15>::GetFormID() const;
template char const * ConcreteFormFactory<BGSHeadPart, 15>::GetFormName() const;
template unsigned int BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSHeadPart *>);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>::GetObjectType() const;
template bool BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSHeadPart *&&);
template bool BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSHeadPart *>);
template bool BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::end() const;
