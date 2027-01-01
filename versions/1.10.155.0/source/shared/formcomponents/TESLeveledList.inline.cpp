// The inline functions and templates of headers that the original's compiler wrote out for TESLeveledList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "shared/tesforms/character/bgskeyword.h"

template bool operator==<BGSKeyword *, unsigned int>(BSTTuple<BGSKeyword *, unsigned int> const &, BSTTuple<BGSKeyword *, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::Add<BGSKeyword *, unsigned int>(BGSKeyword *, unsigned int);
template float BSPow<float>(float, float);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::ConstructItems<unsigned char const &>(unsigned int, unsigned int, unsigned char const &);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BGSKeyword *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<BGSKeyword *, unsigned int> const &);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BGSKeyword *, unsigned int>(unsigned int, unsigned int, BGSKeyword *, unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::CopyTo<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> &) const;
template unsigned int Find<unsigned char, ArrayEqualFunctor<unsigned char, unsigned char>, BSScrapArrayAllocator, unsigned char>(BSTArray<unsigned char, BSScrapArrayAllocator> const &, unsigned char const &, unsigned int, ArrayEqualFunctor<unsigned char, unsigned char> const &);
template unsigned int Find<BSTTuple<BGSKeyword *, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<BGSKeyword *, unsigned int>, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, BGSKeyword *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<BGSKeyword *, unsigned int> const &);
template bool IsInArray<unsigned char, ArrayEqualFunctor<unsigned char, unsigned char>, BSScrapArrayAllocator, unsigned char>(BSTArray<unsigned char, BSScrapArrayAllocator> const &, unsigned char const &, ArrayEqualFunctor<unsigned char, unsigned char> const &);
template bool IsInArray<unsigned char, BSScrapArrayAllocator, unsigned char>(BSTArray<unsigned char, BSScrapArrayAllocator> const &, unsigned char const &);
template BSScrapArray<unsigned char>::BSScrapArray<unsigned char>();
template BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>>::BSScrapArray(BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>> const &);
template BSTArray<unsigned char, BSScrapArrayAllocator>::BSTArray<unsigned char, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::BSTArray(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &);
template BSTTuple<BGSKeyword *, unsigned int>::BSTTuple(BSTTuple<BGSKeyword *, unsigned int> const &);
template BSTTuple<BGSKeyword *, unsigned int>::BSTTuple<BGSKeyword *, unsigned int>();
template BSTArray<unsigned char, BSScrapArrayAllocator>::~BSTArray<unsigned char, BSScrapArrayAllocator>();
template unsigned char const & BSTArray<unsigned char, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BGSKeyword *, unsigned int> & BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword *, unsigned int> const & BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> & BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>>::operator++();
template bool ArrayEqualFunctor<unsigned char, unsigned char>::operator()(unsigned char const &, unsigned char const &) const;
template bool ArrayEqualFunctor<BSTTuple<BGSKeyword *, unsigned int>, BSTTuple<BGSKeyword *, unsigned int>>::operator()(BSTTuple<BGSKeyword *, unsigned int> const &, BSTTuple<BGSKeyword *, unsigned int> const &) const;
template unsigned int BSTArray<unsigned char, BSScrapArrayAllocator>::Add(unsigned char const &);
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword *, unsigned int> const &);
template unsigned int BSTArray<unsigned char, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<unsigned char, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template bool CompareArrays<BSTTuple<BGSKeyword *, unsigned int>, ArrayEqualFunctor<BSTTuple<BGSKeyword *, unsigned int>, BSTTuple<BGSKeyword *, unsigned int>>, BSScrapArrayAllocator, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, ArrayEqualFunctor<BSTTuple<BGSKeyword *, unsigned int>, BSTTuple<BGSKeyword *, unsigned int>> const &);
template bool CompareArrays<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &);
#endif
