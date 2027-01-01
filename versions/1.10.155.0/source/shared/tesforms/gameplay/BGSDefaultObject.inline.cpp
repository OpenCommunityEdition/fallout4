// The inline functions and templates of headers that the original's compiler wrote out for BGSDefaultObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSDefaultObject;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::ConstructItems<BGSDefaultObject *const &>(unsigned int, unsigned int, BGSDefaultObject *const &);
template unsigned int Find<BGSDefaultObject *, ArrayEqualFunctor<BGSDefaultObject *, BGSDefaultObject *>, BSTArrayHeapAllocator, BGSDefaultObject *>(BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator> const &, BGSDefaultObject *const &, unsigned int, ArrayEqualFunctor<BGSDefaultObject *, BGSDefaultObject *> const &);
template bool RemoveFirstEqual<BGSDefaultObject *, ArrayEqualFunctor<BGSDefaultObject *, BGSDefaultObject *>, BSTArrayHeapAllocator, BGSDefaultObject *>(BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator> &, BGSDefaultObject *const &, ArrayEqualFunctor<BGSDefaultObject *, BGSDefaultObject *> const &);
template bool RemoveFirstEqual<BGSDefaultObject *, BSTArrayHeapAllocator, BGSDefaultObject *>(BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator> &, BGSDefaultObject *const &);
template BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>();
template BGSDefaultObject *const & BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BGSDefaultObject *, BGSDefaultObject *>::operator()(BGSDefaultObject *const &, BGSDefaultObject *const &) const;
template unsigned int BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::Add(BGSDefaultObject *const &);
template unsigned int BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
