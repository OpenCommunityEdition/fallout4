// The inline functions and templates of headers that the original's compiler wrote out for CreatureSounds.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "shared/tesforms/character/creaturesounds.h"

template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::ConstructItems<CREATURE_SOUND const &>(unsigned int, unsigned int, CREATURE_SOUND const &);
template bool BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::CopyTo<CREATURE_SOUND, BSTArrayHeapAllocator>(BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> &) const;
template BSTArrayConstIterator<CREATURE_SOUND>::BSTArrayConstIterator(CREATURE_SOUND const *);
template BSTArrayIterator<CREATURE_SOUND>::BSTArrayIterator(CREATURE_SOUND *);
template BSTArrayConstIterator<CREATURE_SOUND>::~BSTArrayConstIterator<CREATURE_SOUND>();
template BSTArrayIterator<CREATURE_SOUND>::~BSTArrayIterator<CREATURE_SOUND>();
template bool BSTArrayConstIterator<CREATURE_SOUND>::operator!=(BSTArrayConstIterator<CREATURE_SOUND> const &) const;
template CREATURE_SOUND & BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::operator[](unsigned int);
template CREATURE_SOUND const & BSTArrayConstIterator<CREATURE_SOUND>::operator*() const;
template CREATURE_SOUND & BSTArrayIterator<CREATURE_SOUND>::operator*() const;
template BSTArrayConstIterator<CREATURE_SOUND> & BSTArrayConstIterator<CREATURE_SOUND>::operator++();
template BSTArrayIterator<CREATURE_SOUND> & BSTArrayIterator<CREATURE_SOUND>::operator++();
template unsigned int BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::Add(CREATURE_SOUND const &);
template unsigned int BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::end() const;
