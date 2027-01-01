// The inline functions and templates of headers that the original's compiler wrote out for BSPathingLOSGridMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"

template void BSTArray<char, BSTArrayHeapAllocator>::ConstructItems<char const &>(unsigned int, unsigned int, char const &);
template bool BSTArray<char, BSTArrayHeapAllocator>::CopyTo<char, BSTArrayHeapAllocator>(BSTArray<char, BSTArrayHeapAllocator> &) const;
template BSTArray<char, BSTArrayHeapAllocator>::BSTArray<char, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<char>::BSTArrayConstIterator(char const *);
template BSTArray<char, BSTArrayHeapAllocator>::~BSTArray<char, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<char>::~BSTArrayConstIterator<char>();
template bool BSTArrayConstIterator<char>::operator!=(BSTArrayConstIterator<char> const &) const;
template char & BSTArray<char, BSTArrayHeapAllocator>::operator[](unsigned int);
template char const & BSTArray<char, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template char const & BSTArrayConstIterator<char>::operator*() const;
template BSTArrayConstIterator<char> & BSTArrayConstIterator<char>::operator++();
template unsigned int BSTArray<char, BSTArrayHeapAllocator>::Add(char const &);
template unsigned int BSTArray<char, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<char, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<char, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<char, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<char, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<char, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<char, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<char> BSTArray<char, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<char> BSTArray<char, BSTArrayHeapAllocator>::end() const;
