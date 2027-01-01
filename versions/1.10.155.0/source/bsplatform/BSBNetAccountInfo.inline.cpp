// The inline functions and templates of headers that the original's compiler wrote out for BSBNetAccountInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"

template bool BSTArray<int, BSTArrayHeapAllocator>::CopyTo<int, BSTArrayHeapAllocator>(BSTArray<int, BSTArrayHeapAllocator> &) const;
template BSTArray<int, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template int const & BSTArrayConstIterator<int>::operator*() const;
template BSTArrayConstIterator<int> & BSTArrayConstIterator<int>::operator++();
template bool BSTArray<int, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<int, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<int, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayConstIterator<int> BSTArray<int, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<int> BSTArray<int, BSTArrayHeapAllocator>::end() const;
