// The inline functions and templates of headers that the original's compiler wrote out for TESFileContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/formcomponents/tesfilecontainer.h"

template void BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::ConstructItems<TESFileArray const *const &>(unsigned int, unsigned int, TESFileArray const *const &);
template unsigned int Find<TESFileArray const *, ArrayEqualFunctor<TESFileArray const *, TESFileArray const *>, BSTArrayHeapAllocator, TESFileArray const *>(BSTArray<TESFileArray const *, BSTArrayHeapAllocator> const &, TESFileArray const *const &, unsigned int, ArrayEqualFunctor<TESFileArray const *, TESFileArray const *> const &);
template unsigned int Find<TESFileArray const *, BSTArrayHeapAllocator, TESFileArray const *>(BSTArray<TESFileArray const *, BSTArrayHeapAllocator> const &, TESFileArray const *const &);
template BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::BSTArray<TESFileArray const *, BSTArrayHeapAllocator>();
template BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::~BSTArray<TESFileArray const *, BSTArrayHeapAllocator>();
template TESFileArray const *& BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESFileArray const *const & BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<TESFileArray const *, TESFileArray const *>::operator()(TESFileArray const *const &, TESFileArray const *const &) const;
template unsigned int BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::Add(TESFileArray const *const &);
template unsigned int BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
