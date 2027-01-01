// The inline functions and templates of headers that the original's compiler wrote out for BSBatchRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiIndexTriShape;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BSCombinedTriShape;
class __declspec(dllexport) BSDynamicLines;
class __declspec(dllexport) BSDynamicTriShape;
class __declspec(dllexport) BSLines;

#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/debrisinstancegroup.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"

template BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::BSTArrayConstIterator(BSBatchRenderer::CommandBufferPassesDataEntry const *);
template BSTArrayConstIterator<BSBatchRenderer::PassGroup>::BSTArrayConstIterator(BSBatchRenderer::PassGroup const *);
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::BSTArrayIterator(BSBatchRenderer::CommandBufferPassesDataEntry *);
template BSTArrayIterator<BSBatchRenderer::PassGroup>::BSTArrayIterator(BSBatchRenderer::PassGroup *);
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::BSTSmallIndexScatterTable();
template BSTArrayConstIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSBatchRenderer::PassGroup>::~BSTArrayConstIterator();
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::~BSTArrayIterator();
template BSTArrayIterator<BSBatchRenderer::PassGroup>::~BSTArrayIterator();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::~BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::~BSTSmallIndexScatterTable();
template bool BSTArrayConstIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::operator!=(BSTArrayConstIterator<BSBatchRenderer::CommandBufferPassesDataEntry> const &) const;
template bool BSTArrayConstIterator<BSBatchRenderer::PassGroup>::operator!=(BSTArrayConstIterator<BSBatchRenderer::PassGroup> const &) const;
template BSBatchRenderer::CommandBufferPassesDataEntry & BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBatchRenderer::CommandBufferPassesDataEntry const & BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSBatchRenderer::PassGroup & BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBatchRenderer::PassGroup const & BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::Clear(bool);
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::GetFirst(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::GetFirst(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::GetNext(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::GetNext(unsigned int) const;
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::Insert(unsigned int, BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> const &);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::Insert(unsigned int, BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> const &);
template void BSSimpleList<unsigned int>::RemoveAll(void (*)(BSSimpleList<unsigned int> *, void *), void *);
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry> BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSBatchRenderer::PassGroup> BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry> BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSBatchRenderer::PassGroup> BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::BaseInsert(unsigned int, BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> const &);
#endif
