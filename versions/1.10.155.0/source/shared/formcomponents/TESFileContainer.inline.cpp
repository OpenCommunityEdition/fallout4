// The inline functions and templates of headers that the original's compiler wrote out for TESFileContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesfilecontainer.h"

template void BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::ConstructItems<TESFileArray const *const &>(unsigned int, unsigned int, TESFileArray const *const &);
template unsigned int Find<TESFileArray const *, ArrayEqualFunctor<TESFileArray const *, TESFileArray const *>, BSTArrayHeapAllocator, TESFileArray const *>(BSTArray<TESFileArray const *, BSTArrayHeapAllocator> const &, TESFileArray const *const &, unsigned int, ArrayEqualFunctor<TESFileArray const *, TESFileArray const *> const &);
template unsigned int Find<TESFileArray const *, BSTArrayHeapAllocator, TESFileArray const *>(BSTArray<TESFileArray const *, BSTArrayHeapAllocator> const &, TESFileArray const *const &);
template BSStaticArray<TESFile *>::BSStaticArray(unsigned int);
template BSStaticArray<TESFile *>::BSStaticArray<TESFile *>();
template BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::BSTArray<TESFileArray const *, BSTArrayHeapAllocator>();
template BSStaticArray<TESFile *>::~BSStaticArray<TESFile *>();
template BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::~BSTArray<TESFileArray const *, BSTArrayHeapAllocator>();
template TESFile *& BSStaticArray<TESFile *>::operator[](unsigned int);
template TESFile *const & BSStaticArray<TESFile *>::operator[](unsigned int) const;
template TESFileArray const *& BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESFileArray const *const & BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<TESFileArray const *, TESFileArray const *>::operator()(TESFileArray const *const &, TESFileArray const *const &) const;
template unsigned int BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::Add(TESFileArray const *const &);
template unsigned int BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSStaticArray<TESFile *>::AllocateElements();
template void BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSStaticArray<TESFile *>::ConstructElements();
template void BSStaticArray<TESFile *>::DeallocateElements();
template void BSStaticArray<TESFile *>::DestructElements();
template void BSTArray<TESFileArray const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template TESFile *const * BSStaticArray<TESFile *>::QBase() const;
template void BSStaticArray<TESFile *>::SetSize(unsigned int);
