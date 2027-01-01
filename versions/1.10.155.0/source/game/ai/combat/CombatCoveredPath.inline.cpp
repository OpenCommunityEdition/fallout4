// The inline functions and templates of headers that the original's compiler wrote out for CombatCoveredPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsfastnavmeshhandles.h"

template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &) const;
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<320> *);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::BSTArrayConstIterator(BSFastNavmeshEdgeHandle const *);
template BSTSmallArrayHeapAllocator<320>::BSTSmallArrayHeapAllocator<320>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>();
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::~BSTArrayConstIterator<BSFastNavmeshEdgeHandle>();
template bool BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator!=(BSTArrayConstIterator<BSFastNavmeshEdgeHandle> const &) const;
template BSFastNavmeshEdgeHandle & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeHandle const & BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator*() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> & BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator++();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<320>::Allocate(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<320>::Deallocate();
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<320>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<320>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<320>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::end() const;
