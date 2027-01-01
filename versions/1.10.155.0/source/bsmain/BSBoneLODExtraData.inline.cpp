// The inline functions and templates of headers that the original's compiler wrote out for BSBoneLODExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsbonelodextradata.h"

template BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSBoneLODTuple>::BSTArrayConstIterator(BSBoneLODTuple const *);
template BSTArrayIterator<BSBoneLODTuple>::BSTArrayIterator(BSBoneLODTuple *);
template BSTArrayConstIterator<BSBoneLODTuple>::~BSTArrayConstIterator<BSBoneLODTuple>();
template BSTArrayIterator<BSBoneLODTuple>::~BSTArrayIterator<BSBoneLODTuple>();
template bool BSTArrayConstIterator<BSBoneLODTuple>::operator!=(BSTArrayConstIterator<BSBoneLODTuple> const &) const;
template BSBoneLODTuple & BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBoneLODTuple & BSTArrayIterator<BSBoneLODTuple>::operator*() const;
template BSTArrayIterator<BSBoneLODTuple> & BSTArrayIterator<BSBoneLODTuple>::operator++();
template bool BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template BSTArrayIterator<BSBoneLODTuple> BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSBoneLODTuple> BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::end();
