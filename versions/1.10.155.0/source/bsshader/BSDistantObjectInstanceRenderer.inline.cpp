// The inline functions and templates of headers that the original's compiler wrote out for BSDistantObjectInstanceRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSDistantObjectInstanceDataBlock;

#include "bscore/bstarray.h"
#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"

template void BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::ConstructItems<BSDistantObjectInstanceRenderer::InstanceBlock const &>(unsigned int, unsigned int, BSDistantObjectInstanceRenderer::InstanceBlock const &);
template void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::ConstructItems<BSDistantObjectInstanceRenderer::InstancedGeom const &>(unsigned int, unsigned int, BSDistantObjectInstanceRenderer::InstancedGeom const &);
template BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator> const &);
template BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::BSTArrayConstIterator(BSDistantObjectInstanceRenderer::InstanceBlock const *);
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::BSTArrayConstIterator(BSDistantObjectInstanceRenderer::InstancedGeom const *);
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::BSTArrayIterator(BSDistantObjectInstanceRenderer::InstanceBlock *);
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::BSTArrayIterator(BSDistantObjectInstanceRenderer::InstancedGeom *);
template BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::~BSTArrayConstIterator();
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::~BSTArrayIterator();
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::operator!=(BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock> const &) const;
template bool BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::operator!=(BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstancedGeom> const &) const;
template BSDistantObjectInstanceRenderer::InstanceBlock & BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSDistantObjectInstanceRenderer::InstanceBlock const & BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::operator*() const;
template BSDistantObjectInstanceRenderer::InstanceBlock & BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::operator*() const;
template BSDistantObjectInstanceRenderer::InstancedGeom & BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::operator*() const;
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock> & BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::operator++();
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock> & BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock>::operator++();
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom> & BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom>::operator++();
template unsigned int BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::Add(BSDistantObjectInstanceRenderer::InstanceBlock const &);
template unsigned int BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Add(BSDistantObjectInstanceRenderer::InstancedGeom const &);
template unsigned int BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock> BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock> BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom> BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstanceBlock> BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSDistantObjectInstanceRenderer::InstanceBlock> BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSDistantObjectInstanceRenderer::InstancedGeom> BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::end();
