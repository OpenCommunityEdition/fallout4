// The inline functions and templates of headers that the original's compiler wrote out for BSGraphicsState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsstate.h"

template BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSGraphics::CameraStateData>::BSTArrayConstIterator(BSGraphics::CameraStateData const *);
template BSTArrayIterator<BSGraphics::CameraStateData>::BSTArrayIterator(BSGraphics::CameraStateData *);
template BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::~BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSGraphics::CameraStateData>::~BSTArrayConstIterator<BSGraphics::CameraStateData>();
template BSTArrayIterator<BSGraphics::CameraStateData>::~BSTArrayIterator<BSGraphics::CameraStateData>();
template bool BSTArrayConstIterator<BSGraphics::CameraStateData>::operator!=(BSTArrayConstIterator<BSGraphics::CameraStateData> const &) const;
template BSGraphics::CameraStateData & BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSGraphics::CameraStateData & BSTArrayIterator<BSGraphics::CameraStateData>::operator*() const;
template BSTArrayIterator<BSGraphics::CameraStateData> & BSTArrayIterator<BSGraphics::CameraStateData>::operator++();
template unsigned int BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BSGraphics::CameraStateData> BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSGraphics::CameraStateData> BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::end();
