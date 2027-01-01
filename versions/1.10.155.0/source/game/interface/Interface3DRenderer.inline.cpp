// The inline functions and templates of headers that the original's compiler wrote out for Interface3DRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsshader/uishaderfxinfo.h"

template BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>();
template BSTArrayConstIterator<UIShaderFXInfo>::BSTArrayConstIterator(UIShaderFXInfo const *);
template BSTArrayIterator<UIShaderFXInfo>::BSTArrayIterator(UIShaderFXInfo *);
template BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>();
template BSTArrayConstIterator<UIShaderFXInfo>::~BSTArrayConstIterator<UIShaderFXInfo>();
template BSTArrayIterator<UIShaderFXInfo>::~BSTArrayIterator<UIShaderFXInfo>();
template bool BSTArrayConstIterator<UIShaderFXInfo>::operator!=(BSTArrayConstIterator<UIShaderFXInfo> const &) const;
template UIShaderFXInfo const & BSTArrayConstIterator<UIShaderFXInfo>::operator*() const;
template UIShaderFXInfo & BSTArrayIterator<UIShaderFXInfo>::operator*() const;
template void BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template BSTArrayIterator<UIShaderFXInfo> BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayConstIterator<UIShaderFXInfo> BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
