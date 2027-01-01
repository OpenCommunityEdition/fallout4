// The inline functions and templates of headers that the original's compiler wrote out for hknpAllShapeViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hknpAllShapeViewer;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/hknpallshapeviewer.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#endif

#ifdef BETAVERSION
template unsigned int AddUnique<hknpWorld *, BSTArrayHeapAllocator>(BSTArray<hknpWorld *, BSTArrayHeapAllocator> &, hknpWorld *const &);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::ConstructItems<hknpWorld *const &>(unsigned int, unsigned int, hknpWorld *const &);
template unsigned int Find<hknpWorld *, ArrayEqualFunctor<hknpWorld *, hknpWorld *>, BSTArrayHeapAllocator, hknpWorld *>(BSTArray<hknpWorld *, BSTArrayHeapAllocator> const &, hknpWorld *const &, unsigned int, ArrayEqualFunctor<hknpWorld *, hknpWorld *> const &);
template unsigned int Find<hknpWorld *, BSTArrayHeapAllocator, hknpWorld *>(BSTArray<hknpWorld *, BSTArrayHeapAllocator> const &, hknpWorld *const &);
template BSTArray<hknpWorld *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<hknpWorld *>::BSTArrayConstIterator(hknpWorld *const *);
template BSTArrayIterator<hknpWorld *>::BSTArrayIterator(hknpWorld **);
template BSTArray<hknpWorld *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<hknpWorld *>::~BSTArrayConstIterator();
template BSTArrayIterator<hknpWorld *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<hknpWorld *>::operator!=(BSTArrayConstIterator<hknpWorld *> const &) const;
template hknpWorld *const & BSTArray<hknpWorld *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hknpWorld *& BSTArrayIterator<hknpWorld *>::operator*() const;
template BSTArrayIterator<hknpWorld *> & BSTArrayIterator<hknpWorld *>::operator++();
template bool ArrayEqualFunctor<hknpWorld *, hknpWorld *>::operator()(hknpWorld *const &, hknpWorld *const &) const;
template unsigned int BSTArray<hknpWorld *, BSTArrayHeapAllocator>::Add(hknpWorld *const &);
template unsigned int BSTArray<hknpWorld *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<hknpWorld *> BSTArray<hknpWorld *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<hknpWorld *> BSTArray<hknpWorld *, BSTArrayHeapAllocator>::end();
#endif
