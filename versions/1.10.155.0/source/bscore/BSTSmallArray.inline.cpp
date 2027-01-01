// The inline functions and templates of headers that the original's compiler wrote out for BSTSmallArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"

template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template BSTArray<float, BSTSmallArrayHeapAllocator<12>>::BSTArray<float, BSTSmallArrayHeapAllocator<12>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<12> *);
template BSTSmallArray<float, 3>::BSTSmallArray<float, 3>();
template BSTSmallArrayHeapAllocator<12>::BSTSmallArrayHeapAllocator<12>();
template BSTArray<float, BSTSmallArrayHeapAllocator<12>>::~BSTArray<float, BSTSmallArrayHeapAllocator<12>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>();
template float & BSTArray<float, BSTSmallArrayHeapAllocator<12>>::operator[](unsigned int);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Add(float &&);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<12>>::AddN(float const &, unsigned int);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<12>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<12>::Allocate(unsigned int, unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<12>::Deallocate();
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Insert(unsigned int, float &&);
template bool BSTArray<float, BSTSmallArrayHeapAllocator<12>>::InsertUninitialized(unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<12>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<12>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<12>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Remove(unsigned int, unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::RemoveLast();
template bool BSTArray<float, BSTSmallArrayHeapAllocator<12>>::SetAllocSize(unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::SetAt(unsigned int, float const &);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::SetFirst(float const &);
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::SetLast(float const &);
