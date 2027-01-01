// The inline functions and templates of headers that the original's compiler wrote out for BSBoneLODExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSBoneLODTuple;
class __declspec(dllexport) BSBoneLODExtraData;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bsmain/bsbonelodextradata.h"

template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::ConstructItems<BSBoneLODTuple const &>(unsigned int, unsigned int, BSBoneLODTuple const &);
template unsigned int FindFirstGreaterEqualSorted<BSBoneLODTuple, ArrayQuickSortFunctor<BSBoneLODTuple>, BSTArrayHeapAllocator, BSBoneLODTuple>(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> const &, BSBoneLODTuple const &, ArrayQuickSortFunctor<BSBoneLODTuple> const &);
template unsigned int FindFirstGreaterEqualSorted<BSBoneLODTuple, ArrayQuickSortFunctor<BSBoneLODTuple>, BSTArrayHeapAllocator, BSBoneLODTuple>(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> const &, BSBoneLODTuple const &, ArrayQuickSortFunctor<BSBoneLODTuple> const &, bool &);
template unsigned int SortedInsert<BSBoneLODTuple, ArrayQuickSortFunctor<BSBoneLODTuple>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> &, BSBoneLODTuple const &, ArrayQuickSortFunctor<BSBoneLODTuple> const &);
template unsigned int SortedInsert<BSBoneLODTuple, BSTArrayHeapAllocator>(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> &, BSBoneLODTuple const &);
template BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSBoneLODTuple>::BSTArrayConstIterator(BSBoneLODTuple const *);
template BSTArrayIterator<BSBoneLODTuple>::BSTArrayIterator(BSBoneLODTuple *);
template BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSBoneLODTuple>::~BSTArrayConstIterator();
template BSTArrayIterator<BSBoneLODTuple>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSBoneLODTuple>::operator!=(BSTArrayConstIterator<BSBoneLODTuple> const &) const;
template BSBoneLODTuple & BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBoneLODTuple & BSTArrayIterator<BSBoneLODTuple>::operator*() const;
template BSTArrayIterator<BSBoneLODTuple> & BSTArrayIterator<BSBoneLODTuple>::operator++();
template int ArrayQuickSortFunctor<BSBoneLODTuple>::operator()(BSBoneLODTuple const &, BSBoneLODTuple const &) const;
template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::Insert(unsigned int, BSBoneLODTuple const &);
template bool BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::SetAt(unsigned int, BSBoneLODTuple const &);
template bool BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSBoneLODTuple> BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSBoneLODTuple> BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::end();
