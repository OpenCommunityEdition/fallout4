// The inline functions and templates of headers that the original's compiler wrote out for CombatTargetMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"

template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<float, unsigned int> const &);
template BSScrapArray<BSTTuple<float, unsigned int>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTTuple<float, unsigned int>::BSTTuple(float const &, unsigned int const &);
template BSTTuple<float, unsigned int>::BSTTuple(BSTTuple<float, unsigned int> const &);
template TupleUtils::FirstObjectSortingFunctor<float, unsigned int>::FirstObjectSortingFunctor<float, unsigned int>();
template BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>();
template BSTTuple<float, unsigned int> & BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, unsigned int> const & BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template int TupleUtils::FirstObjectSortingFunctor<float, unsigned int>::operator()(BSTTuple<float, unsigned int> const &, BSTTuple<float, unsigned int> const &) const;
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, unsigned int> const &);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
