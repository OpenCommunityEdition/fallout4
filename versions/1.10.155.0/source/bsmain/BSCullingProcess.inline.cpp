// The inline functions and templates of headers that the original's compiler wrote out for BSCullingProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4A; }
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSCompoundFrustum;

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bscullingprocess.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiAVObject *const &, bool const &)>(void (&)(NiAVObject *const &, bool const &), bool);
template BSTDefaultScatterTable<NiAVObject *, bool>::BSTDefaultScatterTable();
template BSTHashMap<NiAVObject *, bool, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>();
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::BSTObjectArena();
template BSTScatterTable<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template NiPointer<NiAccumulator>::NiPointer(NiPointer<NiAccumulator> const &);
template NiPointer<NiAccumulator>::NiPointer(NiAccumulator *);
template NiPointer<NiAccumulator>::NiPointer();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::Iterator(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::Iterator();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::Iterator(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator const &);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::Iterator(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::Iterator();
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page::Page(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page **&);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page::Page(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page **&);
template BSTDefaultScatterTable<NiAVObject *, bool>::~BSTDefaultScatterTable();
template BSTHashMap<NiAVObject *, bool, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::~BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>();
template BSTScatterTable<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template NiPointer<NiAccumulator>::~NiPointer();
template NiPointer<NiAccumulator> & NiPointer<NiAccumulator>::operator=(NiPointer<NiAccumulator> const &);
template NiPointer<NiAccumulator> & NiPointer<NiAccumulator>::operator=(NiAccumulator *);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const & BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator=(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &);
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const & BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator=(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &);
template bool BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator==(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::operator==(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator==(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &) const;
template bool BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator::operator!=(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator::operator!=(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator const &) const;
template bool BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator::operator!=(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator const &) const;
template BSCombinedTriShape::WorldData const & BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiAccumulator * NiPointer<NiAccumulator>::Acquire(NiAccumulator *);
template BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Begin() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Begin() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Begin() const;
template void BSTHashMapBase<BSTHashMapTraits<NiAVObject *, bool, BSTDefaultScatterTable<NiAVObject *, bool>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> *);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::End() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::End() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::End() const;
template BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> *);
template char const * BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::PageEnd(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page const *);
template char const * BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::PageEnd(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page const *);
template CullingJob::SubGroup const * BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::PageEndT(BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Page const *);
template BSCuller const * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::PageEndT(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page const *);
template BSCuller const * BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::PageEndT(BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Page const *);
template bool BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::QEmpty() const;
template NiAVObject *const & BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::QKey() const;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::QSize() const;
template BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> & (BSCombinedTriShape::*)(), &BSCombinedTriShape::QWorldDatas>;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<NiAccumulator>::Release(NiAccumulator *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiAVObject *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<NiAVObject *, bool, BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::begin() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::begin() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::begin() const;
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::end() const;
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::end() const;
template BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::end() const;
