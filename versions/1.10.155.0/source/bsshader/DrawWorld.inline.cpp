// The inline functions and templates of headers that the original's compiler wrote out for DrawWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nibound.h"

template BSTArray<NiBound const *, BSTArrayHeapAllocator>::BSTArray<NiBound const *, BSTArrayHeapAllocator>();
template BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>();
template BSTArrayConstIterator<BSCullingGroup>::BSTArrayConstIterator(BSCullingGroup const *);
template BSTArrayIterator<BSCullingGroup>::BSTArrayIterator(BSCullingGroup *);
template BSTArray<NiBound const *, BSTArrayHeapAllocator>::~BSTArray<NiBound const *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSCullingGroup>::~BSTArrayConstIterator<BSCullingGroup>();
template BSTArrayIterator<BSCullingGroup>::~BSTArrayIterator<BSCullingGroup>();
template bool BSTArrayConstIterator<BSCullingGroup>::operator!=(BSTArrayConstIterator<BSCullingGroup> const &) const;
template BSShadowLight::ShadowMapData & BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSCullingGroup & BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template BSCullingGroup & BSTArrayIterator<BSCullingGroup>::operator*() const;
template BSTArrayIterator<BSCullingGroup> & BSTArrayIterator<BSCullingGroup>::operator++();
template unsigned int BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
