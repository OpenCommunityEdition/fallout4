// The inline functions and templates of headers that the original's compiler wrote out for FileFinder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ArchiveManager;

#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bssystem/archive.h"

template unsigned int BSTArray<char const *, BSTArrayHeapAllocator>::Add<char *>(char *);
template void BSTArray<char const *, BSTArrayHeapAllocator>::ConstructItems<char *>(unsigned int, unsigned int, char *);
template BSTArray<char const *, BSTArrayHeapAllocator>::BSTArray<char const *, BSTArrayHeapAllocator>();
template BSSimpleList<char const *>::~BSSimpleList<char const *>();
template BSTArray<char const *, BSTArrayHeapAllocator>::~BSTArray<char const *, BSTArrayHeapAllocator>();
template char const *& BSTArray<char const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<char const *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<char const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<char const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSSimpleList<char const *>::IsEmpty() const;
template void BSTArray<char const *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSSimpleList<char const *>::RemoveAll(void (*)(BSSimpleList<char const *> *, void *), void *);
template void BSTArray<char const *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSSimpleList<char const *>::RemoveHead(void (*)(BSSimpleList<char const *> *, void *), void *);
