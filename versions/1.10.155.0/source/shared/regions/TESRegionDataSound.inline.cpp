// The inline functions and templates of headers that the original's compiler wrote out for TESRegionDataSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) TESRegionSound;
class __declspec(dllexport) TESRegionDataSound;

#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::ConstructItems<TESRegionSound *const &>(unsigned int, unsigned int, TESRegionSound *const &);
template bool TESForm::InitItemT<BGSMusicType>(BGSMusicType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMusicType, TESForm::DefaultFormIDResolver<BGSMusicType>>(BGSMusicType *&, unsigned int &, TESForm *);
template BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::BSTArray<TESRegionSound *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<TESRegionSound *>::BSTArrayConstIterator(TESRegionSound *const *);
template BSTArrayConstIterator<TESRegionSound *>::BSTArrayConstIterator(BSTArrayConstIterator<TESRegionSound *> const &);
template BSTArrayIterator<TESRegionSound *>::BSTArrayIterator(TESRegionSound **);
template BSTArrayIterator<TESRegionSound *>::BSTArrayIterator(BSTArrayIterator<TESRegionSound *> const &);
template BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::~BSTArray<TESRegionSound *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<TESRegionSound *>::~BSTArrayConstIterator<TESRegionSound *>();
template BSTArrayIterator<TESRegionSound *>::~BSTArrayIterator<TESRegionSound *>();
template BSTArrayIterator<TESRegionSound *> const & BSTArrayIterator<TESRegionSound *>::operator=(BSTArrayIterator<TESRegionSound *> const &);
template bool BSTArrayConstIterator<TESRegionSound *>::operator!=(BSTArrayConstIterator<TESRegionSound *> const &) const;
template TESRegionSound *& BSTArrayIterator<TESRegionSound *>::operator*() const;
template BSTArrayIterator<TESRegionSound *> & BSTArrayIterator<TESRegionSound *>::operator++();
template BGSMusicType * TESForm::DefaultFormIDResolver<BGSMusicType>::operator()(unsigned int &);
template unsigned int BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::Add(TESRegionSound *const &);
template unsigned int BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESRegionSound *>);
template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESRegionSound *> BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESRegionSound *>);
template BSTArrayIterator<TESRegionSound *> BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<TESRegionSound *>);
template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<TESRegionSound *> BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESRegionSound *> BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::end();
