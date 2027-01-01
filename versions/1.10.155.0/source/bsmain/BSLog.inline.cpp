// The inline functions and templates of headers that the original's compiler wrote out for BSLog.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bslog.h"
#include "bsmain/bslog.local.h"

template void BSTArray<BSLog *, BSTArrayHeapAllocator>::ConstructItems<BSLog *const &>(unsigned int, unsigned int, BSLog *const &);
template unsigned int Find<BSLog *, ArrayEqualFunctor<BSLog *, BSLog *>, BSTArrayHeapAllocator, BSLog *>(BSTArray<BSLog *, BSTArrayHeapAllocator> const &, BSLog *const &, unsigned int, ArrayEqualFunctor<BSLog *, BSLog *> const &);
template unsigned int Find<BSLog *, BSTArrayHeapAllocator, BSLog *>(BSTArray<BSLog *, BSTArrayHeapAllocator> const &, BSLog *const &);
template BSTArray<BSLog *, BSTArrayHeapAllocator>::BSTArray();
template BSTSingletonImplicit<LogWriteThread>::BSTSingletonImplicit();
template BSTArray<BSLog *, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonImplicit<LogWriteThread>::~BSTSingletonImplicit();
template BSLog *& BSTArray<BSLog *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLog *const & BSTArray<BSLog *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSLog *, BSLog *>::operator()(BSLog *const &, BSLog *const &) const;
template unsigned int BSTArray<BSLog *, BSTArrayHeapAllocator>::Add(BSLog *const &);
template unsigned int BSTArray<BSLog *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSLog *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSLog *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSLog *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template LogWriteThread & BSTSingletonImplicit<LogWriteThread>::QInstance();
template void BSTArray<BSLog *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
