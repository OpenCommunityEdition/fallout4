// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadHistory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSaveLoadHistory;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "game/savegame/bgssaveloadhistory.h"

template void AllocateSufficient<char *, BSTArrayHeapAllocator>(BSTArray<char *, BSTArrayHeapAllocator> &, unsigned int);
template void ClearArrayOfArrays<char, BSTArrayHeapAllocator>(BSTArray<char *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<char *, BSTArrayHeapAllocator>::ConstructItems<char *const &>(unsigned int, unsigned int, char *const &);
template BSContainer::ForEachResult BSTArray<char *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayDeleteArrayElements<char>>(BSContainer::ArrayDeleteArrayElements<char> &);
template BSContainer::ArrayDeleteArrayElements<char>::ArrayDeleteArrayElements<char>();
template BSTArray<char *, BSTArrayHeapAllocator>::BSTArray<char *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<char *>::BSTArrayConstIterator(char *const *);
template BSTArrayIterator<char *>::BSTArrayIterator(char **);
template BSTArray<char *, BSTArrayHeapAllocator>::~BSTArray<char *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<char *>::~BSTArrayConstIterator<char *>();
template BSTArrayIterator<char *>::~BSTArrayIterator<char *>();
template bool BSTArrayConstIterator<char *>::operator!=(BSTArrayConstIterator<char *> const &) const;
template char *& BSTArrayIterator<char *>::operator*() const;
template BSTArrayIterator<char *> & BSTArrayIterator<char *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayDeleteArrayElements<char>::operator()(char *);
template unsigned int BSTArray<char *, BSTArrayHeapAllocator>::Add(char *const &);
template unsigned int BSTArray<char *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<char *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<char *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template char *const & BSTArray<char *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTArray<char *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<char *, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<char *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<char *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<char *, BSTArrayHeapAllocator>::Swap(BSTArray<char *, BSTArrayHeapAllocator> &);
template BSTArrayIterator<char *> BSTArray<char *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<char *> BSTArray<char *, BSTArrayHeapAllocator>::end();
