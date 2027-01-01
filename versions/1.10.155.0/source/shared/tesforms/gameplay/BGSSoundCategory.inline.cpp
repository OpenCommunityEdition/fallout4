// The inline functions and templates of headers that the original's compiler wrote out for BGSSoundCategory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSoundCategory;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &);
template unsigned int Find<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>(BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>(BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &);
template bool TESForm::InitItemT<BGSSoundCategory>(BGSSoundCategory *&, unsigned int &);
template bool IsInArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>(BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>(BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &);
template BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const *);
template BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::BSTArrayIterator(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> **);
template BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>();
template ConcreteFormFactory<BGSSoundCategory, 134>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>::ConcreteObjectFormFactory(char const *);
template BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::~BSTArrayConstIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>();
template BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::~BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>();
template ConcreteFormFactory<BGSSoundCategory, 134>::~ConcreteFormFactory<BGSSoundCategory, 134>();
template ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>::~ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>();
template bool BSTArrayConstIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *> const &) const;
template BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const & BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *& BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *> & BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *>::operator()(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<BGSSoundCategory, 134>::Create();
template void BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSSoundCategory, 134>::GetFormID() const;
template char const * ConcreteFormFactory<BGSSoundCategory, 134>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>::GetObjectType() const;
template void BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::Notify(BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent const &);
template void BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::RegisterSink(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *);
template void BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::UnregisterSink(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *);
template BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *> BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *> BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *, BSTArrayHeapAllocator>::end();
