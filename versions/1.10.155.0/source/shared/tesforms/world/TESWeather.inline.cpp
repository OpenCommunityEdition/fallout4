// The inline functions and templates of headers that the original's compiler wrote out for TESWeather.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "shared/tesforms/world/tesweather.local.h"
#endif

template bool TESForm::InitItemT<BGSSoundDescriptorForm>(BGSSoundDescriptorForm *&, unsigned int &);
template unsigned int RemoveAllEqual<TESObjectSTAT *, ArrayEqualFunctor<TESObjectSTAT *, TESObjectSTAT const *>, BSTArrayHeapAllocator, TESObjectSTAT const *>(BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator> &, TESObjectSTAT const *const &, ArrayEqualFunctor<TESObjectSTAT *, TESObjectSTAT const *> const &);
template unsigned int RemoveAllEqual<TESObjectSTAT *, BSTArrayHeapAllocator, TESObjectSTAT const *>(BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator> &, TESObjectSTAT const *const &);
template TESObjectSTAT *&& std::move<TESObjectSTAT *&>(TESObjectSTAT *&);
template BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<TESObjectSTAT *>::BSTArrayConstIterator(TESObjectSTAT *const *);
template BSTArrayConstIterator<TESObjectSTAT *>::BSTArrayConstIterator(BSTArrayConstIterator<TESObjectSTAT *> const &);
template BSTArrayIterator<TESObjectSTAT *>::BSTArrayIterator(TESObjectSTAT **);
template BSTArrayIterator<TESObjectSTAT *>::BSTArrayIterator(BSTArrayIterator<TESObjectSTAT *> const &);
template BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::~BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<TESObjectSTAT *>::~BSTArrayConstIterator<TESObjectSTAT *>();
template BSTArrayIterator<TESObjectSTAT *>::~BSTArrayIterator<TESObjectSTAT *>();
template BSTArrayIterator<TESObjectSTAT *> const & BSTArrayIterator<TESObjectSTAT *>::operator=(BSTArrayIterator<TESObjectSTAT *> const &);
template bool BSTArrayConstIterator<TESObjectSTAT *>::operator!=(BSTArrayConstIterator<TESObjectSTAT *> const &) const;
template TESObjectSTAT *& BSTArrayIterator<TESObjectSTAT *>::operator*() const;
template BSTArrayIterator<TESObjectSTAT *> & BSTArrayIterator<TESObjectSTAT *>::operator++();
template bool ArrayEqualFunctor<TESObjectSTAT *, TESObjectSTAT const *>::operator()(TESObjectSTAT *const &, TESObjectSTAT const *const &) const;
template unsigned int BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::Add(TESObjectSTAT *&&);
template unsigned int BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESObjectSTAT *>);
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESObjectSTAT *>);
template BSTArrayIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::ForEach<SkyStaticFunctors::InitSkyStaticFunctor>(SkyStaticFunctors::InitSkyStaticFunctor &);
#endif
