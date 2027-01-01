// The inline functions and templates of headers that the original's compiler wrote out for BSMeshCombiner.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPackedCombinedGeomDataExtra;
struct __declspec(dllexport) MeshOffsetsEntry;
class __declspec(dllexport) BSLeafAnimNode;
class __declspec(dllexport) BSMeshLODTriShape;

#include <new>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bsmeshcombiner.h"
#include "bsshader/bsmeshcombinerutility.h"
#include "bsshader/bsmeshlodtrishape.h"
#include "bsshader/bspackedcombinedgeomdataextra.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::ConstructItems<BSMeshCombiner::ShapeEntry const &>(unsigned int, unsigned int, BSMeshCombiner::ShapeEntry const &);
template bool BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<unsigned short>(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, void const *const &, unsigned short const &, unsigned short &, bool);
template bool BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, BSTriShape const *const &, BSTriShape const *const &, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<unsigned short>(void const *const &, unsigned short const &, unsigned short &, bool);
template bool BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTriShape const *const &, BSTriShape const *const &, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSStaticTriShapeDB::CpuBuffer *const &, unsigned int const &)>(void (&)(BSStaticTriShapeDB::CpuBuffer *const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSGraphics::TriShape *const &, unsigned int const &)>(void (&)(BSGraphics::TriShape *const &, unsigned int const &), bool);
template bool BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<unsigned short>(void const *const &, unsigned short const &, unsigned short &);
template bool BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTriShape const *const &, BSTriShape const *const &, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSMeshCombinerUtility::AutoBuffer && std::move<BSMeshCombinerUtility::AutoBuffer &>(BSMeshCombinerUtility::AutoBuffer &);
template BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSMeshCombiner::DescEntry>::BSTArrayConstIterator(BSMeshCombiner::DescEntry const *);
template BSTArrayConstIterator<NiPointer<BSTriShape>>::BSTArrayConstIterator(NiPointer<BSTriShape> const *);
template BSTArrayIterator<BSMeshCombiner::DescEntry>::BSTArrayIterator(BSMeshCombiner::DescEntry *);
template BSTArrayIterator<NiPointer<BSTriShape>>::BSTArrayIterator(NiPointer<BSTriShape> *);
template BSTBTree<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTree<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTDefaultScatterTable<BSStaticTriShapeDB::CpuBuffer *, unsigned int>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSGraphics::TriShape *, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSGraphics::TriShape *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, BSTDefaultScatterTable<BSStaticTriShapeDB::CpuBuffer *, unsigned int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSGraphics::TriShape *, unsigned int, BSTDefaultScatterTable<BSGraphics::TriShape *, unsigned int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSTriShape const *, BSTriShape const *, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<void const *, unsigned short, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScatterTable<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScrapSet<BSTriShape const *>::BSTScrapSet();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<unsigned short>::PreviousValueInvokedDetect(unsigned short &);
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<BSTriShape const *>::Entry::Entry(BSTScrapSet<BSTriShape const *>::Entry const &);
template BSTScrapSet<BSTriShape const *>::Entry::Entry();
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSMeshCombiner::DescEntry>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSTriShape>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSMeshCombiner::DescEntry>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSTriShape>>::~BSTArrayIterator();
template BSTBTree<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTree<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDefaultScatterTable<BSStaticTriShapeDB::CpuBuffer *, unsigned int>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSGraphics::TriShape *, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSGraphics::TriShape *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, BSTDefaultScatterTable<BSStaticTriShapeDB::CpuBuffer *, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSGraphics::TriShape *, unsigned int, BSTDefaultScatterTable<BSGraphics::TriShape *, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSTriShape const *, BSTriShape const *, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<void const *, unsigned short, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScatterTable<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScrapSet<BSTriShape const *>::~BSTScrapSet();
template BSTScrapSet<BSTriShape const *>::Entry::~Entry();
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<unsigned short> const & BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<unsigned short>::operator=(unsigned short const &);
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(BSTriShape const *const &);
template BSTScrapSet<BSTriShape const *>::Entry const & BSTScrapSet<BSTriShape const *>::Entry::operator=(BSTScrapSet<BSTriShape const *>::Entry const &);
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(BSTriShape const *const &);
template bool BSTArrayConstIterator<BSMeshCombiner::DescEntry>::operator!=(BSTArrayConstIterator<BSMeshCombiner::DescEntry> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSTriShape>>::operator!=(BSTArrayConstIterator<NiPointer<BSTriShape>> const &) const;
template BSMeshCombiner::DescEntry & BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMeshCombiner::ShapeEntry & BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMeshCombiner::ShapeEntry const & BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSMeshCombiner::DescEntry & BSTArrayIterator<BSMeshCombiner::DescEntry>::operator*() const;
template NiPointer<BSTriShape> & BSTArrayIterator<NiPointer<BSTriShape>>::operator*() const;
template BSTArrayIterator<BSMeshCombiner::DescEntry> & BSTArrayIterator<BSMeshCombiner::DescEntry>::operator++();
template BSTArrayIterator<NiPointer<BSTriShape>> & BSTArrayIterator<NiPointer<BSTriShape>>::operator++();
template BSContainer::ForEachResult BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSTriShape const *const &, BSTriShape const *const &);
template BSContainer::ForEachResult BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(void const *const &, unsigned short const &);
template unsigned int BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::Add(BSMeshCombiner::ShapeEntry const &);
template bool BSTScrapSet<BSTriShape const *>::AddElementUnique(BSTriShape const *const &);
template unsigned int BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSTriShape const *, BSTriShape const *, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::Clear(bool);
template void BSTScrapSet<BSTriShape const *>::Clear(bool);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSStaticTriShapeDB::CpuBuffer *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSGraphics::TriShape *const &, unsigned int const &);
template BSStaticTriShapeDB::CpuBuffer *const & BSTScatterTableDefaultKVStorage<BSStaticTriShapeDB::CpuBuffer *, unsigned int>::QKey() const;
template BSGraphics::TriShape *const & BSTScatterTableDefaultKVStorage<BSGraphics::TriShape *, unsigned int>::QKey() const;
template BSStaticTriShapeDB::CpuBuffer *const & BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSGraphics::TriShape *const & BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTriShape const *const & BSTScrapSet<BSTriShape const *>::Entry::QKey() const;
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<void * (BSMeshCombinerUtility::AutoBuffer::*)(), &BSMeshCombinerUtility::AutoBuffer::QPtr>;
template BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BSStaticTriShapeDB::CpuBuffer *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<BSGraphics::TriShape *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSGraphics::TriShape *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTriShape const *const & BSTScrapSet<BSTriShape const *>::Entry::QValue() const;
template void BSTScrapSet<BSTriShape const *>::Entry::Set(BSTriShape const *const &, BSTriShape const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSTriShape const *, BSTriShape const *, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(BSTriShape const *const &, BSTriShape const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<void const *, unsigned short, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(void const *const &, unsigned short const &, unsigned short &);
template bool BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(BSTriShape const *const &, BSTriShape const *const &);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<BSTriShape const *>::Entry::SetValue(BSTriShape const *const &);
template void BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTArrayIterator<BSMeshCombiner::DescEntry> BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSTriShape>> BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSMeshCombiner::DescEntry> BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<BSTriShape>> BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0) { ::new (p) BSMeshCombinerUtility::AutoBuffer(a0); }
void EmitCall2(void *p) { ::new (p) BSMeshCombiner::ShapeEntry(); }
void EmitCall3(BSMeshCombinerUtility::AutoBuffer *p) { p->BSMeshCombinerUtility::AutoBuffer::~AutoBuffer(); }
#pragma inline_depth()
