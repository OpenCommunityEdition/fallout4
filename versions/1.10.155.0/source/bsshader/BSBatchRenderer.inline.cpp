// The inline functions and templates of headers that the original's compiler wrote out for BSBatchRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) PersistentPassList;
struct __declspec(dllexport) SkinRenderData;
class __declspec(dllexport) BSMultiIndexTriShape;
class __declspec(dllexport) BSRenderPass;
class __declspec(dllexport) BSShader;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BSCombinedTriShape;
class __declspec(dllexport) BSDynamicLines;
class __declspec(dllexport) BSDynamicTriShape;
class __declspec(dllexport) BSMultiStreamInstanceTriShape;
class __declspec(dllexport) BSLines;

#include <new>
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/debrisinstancegroup.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::BSTArrayConstIterator(BSBatchRenderer::CommandBufferPassesDataEntry const *);
template BSTArrayConstIterator<BSBatchRenderer::PassGroup>::BSTArrayConstIterator(BSBatchRenderer::PassGroup const *);
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::BSTArrayIterator(BSBatchRenderer::CommandBufferPassesDataEntry *);
template BSTArrayIterator<BSBatchRenderer::PassGroup>::BSTArrayIterator(BSBatchRenderer::PassGroup *);
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::BSTSmallIndexScatterTable();
template BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::~BSTArray();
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
template BSBatchRenderer::CommandBufferPassesDataEntry & BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::operator*() const;
template BSBatchRenderer::PassGroup & BSTArrayIterator<BSBatchRenderer::PassGroup>::operator*() const;
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry> & BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry>::operator++();
template BSTArrayIterator<BSBatchRenderer::PassGroup> & BSTArrayIterator<BSBatchRenderer::PassGroup>::operator++();
template unsigned int BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<void (BSBatchRenderer::PassGroup::*)(BSRenderPass *), &BSBatchRenderer::PassGroup::AddUnsorted>;
template bool BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::BaseInsert(unsigned int, BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> const &);
template bool BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::BaseInsert(unsigned int, BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> const &);
template void BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::Clear(bool);
template void BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::GetFirst(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::GetFirst(unsigned int) const;
template struct Emit<BSGeometry * (BSBatchRenderer::GeometryGroup::*)(), &BSBatchRenderer::GeometryGroup::GetGeom>;
template struct Emit<BSRenderPass * (BSBatchRenderer::PassGroup::*)() const, &BSBatchRenderer::PassGroup::GetHead>;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::GetNext(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::GetNext(unsigned int) const;
template struct Emit<PersistentPassList * (BSBatchRenderer::GeometryGroup::*)(), &BSBatchRenderer::GeometryGroup::GetPassList>;
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::Insert(unsigned int, BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> const &);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::Insert(unsigned int, BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> const &);
template struct Emit<unsigned short (BSBatchRenderer::PassGroup::*)() const, &BSBatchRenderer::PassGroup::QCommandBufferPasses>;
template struct Emit<float (BSBatchRenderer::GeometryGroup::*)() const, &BSBatchRenderer::GeometryGroup::QDepth>;
template struct Emit<unsigned int (*)(const BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> &, unsigned int), &BSBatchRenderer::CommandBufferPassesMapAccess::QKeyHash>;
template struct Emit<unsigned int (*)(const BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> &, unsigned int), &BSBatchRenderer::RenderPassMapAccess::QKeyHash>;
template struct Emit<unsigned int (BSBatchRenderer::PassGroup::*)() const, &BSBatchRenderer::PassGroup::QNextPassGroup>;
template struct Emit<unsigned int (BSBatchRenderer::PassGroup::*)() const, &BSBatchRenderer::PassGroup::QPassEnum>;
template void BSSimpleList<unsigned int>::RemoveAll(void (*)(BSSimpleList<unsigned int> *, void *), void *);
template struct Emit<void (BSBatchRenderer::GeometryGroup::*)(), &BSBatchRenderer::GeometryGroup::RemoveHead>;
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess>>::Resize(BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator> const &);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess>>::Resize(BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator> const &);
template struct Emit<void (BSBatchRenderer::PassGroup::*)(unsigned int), &BSBatchRenderer::PassGroup::SetCommandBufferPasses>;
template struct Emit<void (BSBatchRenderer::GeometryGroup::*)(float), &BSBatchRenderer::GeometryGroup::SetDepth>;
template struct Emit<void (BSBatchRenderer::GeometryGroup::*)(unsigned int, bool), &BSBatchRenderer::GeometryGroup::SetFlag>;
template struct Emit<void (BSBatchRenderer::PassGroup::*)(unsigned int), &BSBatchRenderer::PassGroup::SetNextPassGroup>;
template struct Emit<void (BSBatchRenderer::PassGroup::*)(unsigned int), &BSBatchRenderer::PassGroup::SetPassEnum>;
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry> BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSBatchRenderer::PassGroup> BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSBatchRenderer::CommandBufferPassesDataEntry> BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSBatchRenderer::PassGroup> BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0) { ::new (p) BSBatchRenderer::GeometryGroup(a0); }
void EmitCall2(void *p) { ::new (p) BSBatchRenderer::PassGroup(); }
void EmitCall3(void *p) { ::new (p) BSBatchRenderer::SimpleListCache(); }
void EmitCall4(BSBatchRenderer::PassGroup *p) { p->BSBatchRenderer::PassGroup::~PassGroup(); }
#pragma inline_depth()
