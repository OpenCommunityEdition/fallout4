// The inline functions and templates of headers that the original's compiler wrote out for BSCullingProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4A; }
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) BSCullingGroup;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSCompoundFrustum;
class __declspec(dllexport) BSCuller;

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bscullingprocess.local.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderaccumulator.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiAVObject *const &, bool const &)>(void (&)(NiAVObject *const &, bool const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiAVObject *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiAVObject *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<CullingJob::BatchCull::BatchParam>::BSTArrayConstIterator(CullingJob::BatchCull::BatchParam const *);
template BSTArrayIterator<CullingJob::BatchCull::BatchParam>::BSTArrayIterator(CullingJob::BatchCull::BatchParam *);
template BSTDefaultScatterTable<NiAVObject *, bool>::BSTDefaultScatterTable();
template BSTHashMap<NiAVObject *, bool, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::BSTHashMapBase();
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::BSTObjectArena();
template BSTScatterTable<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::BSTScatterTableDefaultKVStorage(NiAVObject *const &, bool const &);
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *, NiAVObject *const &, bool const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<CullingJob::BatchCull, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<CullerArenaScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<CullingJob::SubGroupScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<NiAccumulator>::NiPointer(NiPointer<NiAccumulator> const &);
template NiPointer<NiAccumulator>::NiPointer(NiAccumulator *);
template NiPointer<NiAccumulator>::NiPointer();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::Iterator(CullingJob::SubGroup *, BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page *);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::Iterator(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::Iterator();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::Iterator(BSCuller *, BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page *);
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::Iterator(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator const &);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::Iterator(BSCuller *, BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page *);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::Iterator(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::Iterator();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page::Page(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page **&);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page::Page(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page **&);
template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<CullingJob::BatchCull::BatchParam>::~BSTArrayConstIterator();
template BSTArrayIterator<CullingJob::BatchCull::BatchParam>::~BSTArrayIterator();
template BSTDefaultScatterTable<NiAVObject *, bool>::~BSTDefaultScatterTable();
template BSTHashMap<NiAVObject *, bool, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::~BSTHashMapBase();
template BSTScatterTable<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<CullingJob::BatchCull, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<CullerArenaScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<CullingJob::SubGroupScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<NiAccumulator>::~NiPointer();
template NiPointer<NiAccumulator> & NiPointer<NiAccumulator>::operator=(NiPointer<NiAccumulator> const &);
template NiPointer<NiAccumulator> & NiPointer<NiAccumulator>::operator=(NiAccumulator *);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const & BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator=(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const & BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator=(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template bool BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator==(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::operator==(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator==(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &) const;
template bool BSTArrayConstIterator<CullingJob::BatchCull::BatchParam>::operator!=(BSTArrayConstIterator<CullingJob::BatchCull::BatchParam> const &) const;
template bool BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator!=(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::operator!=(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator!=(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &) const;
template CullingJob::BatchCull::BatchParam & BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::operator[](unsigned int);
template CullingJob::BatchCull::CullParam & BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSCombinedTriShape::WorldData const & BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<NiAccumulator>, NiAccumulator *>;
template NiAccumulator * NiPointer<NiAccumulator>::operator->() const;
template CullingJob::BatchCull::BatchParam & BSTArrayIterator<CullingJob::BatchCull::BatchParam>::operator*() const;
template CullingJob::SubGroup & BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator*();
template BSCuller & BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::operator*();
template BSCuller & BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator*();
template BSTArrayIterator<CullingJob::BatchCull::BatchParam> & BSTArrayIterator<CullingJob::BatchCull::BatchParam>::operator++();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator & BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator++();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator & BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::operator++();
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator & BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator++();
template NiAccumulator * NiPointer<NiAccumulator>::Acquire(NiAccumulator *);
template unsigned int BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::AddUninitialized();
template BSCuller * BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Allocate();
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Begin() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Begin() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Begin() const;
template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *, NiAVObject *const &, bool const &);
template CullingJob::BatchCull * BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::Destroy(CullingJob::BatchCull *);
template void BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>::Destroy(CullerArenaScrapHeap *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::End() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::End() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::GetAt(NiAVObject *const &, bool &) const;
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(NiAVObject *const &, bool &) const;
template struct Emit<bool (BSFadeNode::FlattenedGeometryData::*)(unsigned int) const, &BSFadeNode::FlattenedGeometryData::GetFlags>;
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<CullingJob::BatchCull, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>>>::InitSDM();
template bool BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<CullingJob::BatchCull, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CullerArenaScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>>>::KillSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiAVObject *const &, bool const &);
template char const * BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::PageEnd(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page const *);
template char const * BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::PageEnd(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page const *);
template CullingJob::SubGroup const * BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::PageEndT(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page const *);
template BSCuller const * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::PageEndT(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page const *);
template BSCuller const * BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::PageEndT(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page const *);
template unsigned int BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<const NiBound & (BSFadeNode::FlattenedGeometryData::*)() const, &BSFadeNode::FlattenedGeometryData::QBound>;
template void * BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::QBuffer();
template bool BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::QEmpty() const;
template CullingJob::BatchCull & BSTSingletonSDM<CullingJob::BatchCull, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CullerArenaScrapHeap & BSTSingletonSDM<CullerArenaScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CullingJob::SubGroupScrapHeap & BSTSingletonSDM<CullingJob::SubGroupScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CullingJob::BatchCull & BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>>>::QInstance();
template CullerArenaScrapHeap & BSTSingletonSDMBase<BSTSDMTraits<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>>>::QInstance();
template CullingJob::SubGroupScrapHeap & BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>>>::QInstance();
template CullingJob::BatchCull *& BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>>>::QInstancePtr();
template CullerArenaScrapHeap *& BSTSingletonSDMBase<BSTSDMTraits<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>>>::QInstancePtr();
template CullingJob::SubGroupScrapHeap *& BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>>>::QInstancePtr();
template NiAVObject *const & BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::QKey() const;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::QSize() const;
template BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> & (BSCombinedTriShape::*)(), &BSCombinedTriShape::QWorldDatas>;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<NiAccumulator>::Release(NiAccumulator *);
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::SetAt(NiAVObject *const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiAVObject *const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<NiAVObject *, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template BSTArrayIterator<CullingJob::BatchCull::BatchParam> BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::begin() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::begin() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::begin() const;
template BSTArrayIterator<CullingJob::BatchCull::BatchParam> BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::end();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::end() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::end() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::end() const;

#ifdef BETAVERSION
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::~BSTObjectArena();
template void BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::ClearFront(bool);
template CullerArenaScrapHeap * BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>::Create();
template CullingJob::SubGroupScrapHeap * BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::Create();
template void BSTSingletonSDM<CullerArenaScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CullingJob::SubGroupScrapHeap, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer<CullerArenaScrapHeap>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>>>::InitSDM();
#endif
