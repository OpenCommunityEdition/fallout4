// The inline functions and templates of headers that the original's compiler wrote out for BSCombinedTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"

template void BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::ConstructItems<BSGraphics::Texture *const &>(unsigned int, unsigned int, BSGraphics::Texture *const &);
template BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>();
template BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::~BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>();
template unsigned int & BSStaticArray<unsigned int>::operator[](unsigned int);
template unsigned int BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::Add(BSGraphics::Texture *const &);
template unsigned int BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSStaticArray<unsigned int>::AllocateElements();
template void BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::Clear(bool);
template void BSStaticArray<unsigned int>::ConstructElements();
template void BSStaticArray<unsigned int>::DeallocateElements();
template void BSStaticArray<unsigned int>::DestructElements();
template void BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSStaticArray<unsigned int>::SetSize(unsigned int);
