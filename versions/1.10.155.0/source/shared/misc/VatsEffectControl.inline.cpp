// The inline functions and templates of headers that the original's compiler wrote out for VatsEffectControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometrySegmentFlagData;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) OldScreenEffectControl;
class __declspec(dllexport) VatsEffectTarget;
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) VatsEffectControl;
class __declspec(dllexport) ImageSpaceEffect;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/oldscreeneffectcontrol.h"
#include "shared/misc/vatseffectcontrol.h"

template bool BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator==<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::Add<BSGeometrySegmentData *>(BSGeometrySegmentData *);
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::Add<NiAVObject *>(NiAVObject *);
template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::ConstructItems<NiPointer<NiAVObject> const &>(unsigned int, unsigned int, NiPointer<NiAVObject> const &);
template void BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::ConstructItems<BSGeometrySegmentData *>(unsigned int, unsigned int, BSGeometrySegmentData *);
template void BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::ConstructItems<NiAVObject *>(unsigned int, unsigned int, NiAVObject *);
template unsigned int Find<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned int, unsigned int> const &);
template unsigned int Find<unsigned int, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &);
template unsigned int Find<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const &);
template bool RemoveFirstEqual<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &, ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const &);
template bool RemoveFirstEqual<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &);
template BSScrapArray<NiPointer<BSGeometrySegmentData>>::BSScrapArray(unsigned int);
template BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>();
template BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<32> *);
template BSTArrayConstIterator<VatsEffectTarget::GeometrySegmentState>::BSTArrayConstIterator(VatsEffectTarget::GeometrySegmentState const *);
template BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayConstIterator<NiPointer<BSGeometrySegmentData>>::BSTArrayConstIterator(NiPointer<BSGeometrySegmentData> const *);
template BSTArrayIterator<VatsEffectTarget::GeometrySegmentState>::BSTArrayIterator(VatsEffectTarget::GeometrySegmentState *);
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<NiPointer<BSGeometrySegmentData>>::BSTArrayIterator(NiPointer<BSGeometrySegmentData> *);
template BSTDefaultScatterTable<unsigned int, BSFixedString>::BSTDefaultScatterTable<unsigned int, BSFixedString>();
template BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable>::BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>();
template BSTScatterTable<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmallArray<NiPointer<NiAVObject>, 4>::BSTSmallArray<NiPointer<NiAVObject>, 4>();
template BSTSmallArrayHeapAllocator<32>::BSTSmallArrayHeapAllocator<32>();
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<BSGeometrySegmentData>::NiPointer(BSGeometrySegmentData *);
template NiPointer<BSGeometrySegmentData>::NiPointer<BSGeometrySegmentData>();
template NiPointer<NiCamera>::NiPointer(NiCamera *);
template BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::~BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>();
template BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::~BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>();
template BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::~BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>();
template BSTArrayConstIterator<VatsEffectTarget::GeometrySegmentState>::~BSTArrayConstIterator<VatsEffectTarget::GeometrySegmentState>();
template BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>();
template BSTArrayConstIterator<NiPointer<BSGeometrySegmentData>>::~BSTArrayConstIterator<NiPointer<BSGeometrySegmentData>>();
template BSTArrayIterator<VatsEffectTarget::GeometrySegmentState>::~BSTArrayIterator<VatsEffectTarget::GeometrySegmentState>();
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>();
template BSTArrayIterator<NiPointer<BSGeometrySegmentData>>::~BSTArrayIterator<NiPointer<BSGeometrySegmentData>>();
template BSTDefaultScatterTable<unsigned int, BSFixedString>::~BSTDefaultScatterTable<unsigned int, BSFixedString>();
template BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>();
template BSTScatterTable<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::~BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>();
template BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<BSGeometrySegmentData>::~NiPointer<BSGeometrySegmentData>();
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const &);
template NiPointer<BSGeometrySegmentData> & NiPointer<BSGeometrySegmentData>::operator=(NiPointer<BSGeometrySegmentData> const &);
template bool BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<VatsEffectTarget::GeometrySegmentState>::operator!=(BSTArrayConstIterator<VatsEffectTarget::GeometrySegmentState> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSGeometrySegmentData>>::operator!=(BSTArrayConstIterator<NiPointer<BSGeometrySegmentData>> const &) const;
template bool NiPointer<NiCamera>::operator!=(NiCamera *) const;
template VatsEffectTarget::GeometrySegmentState & BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<NiAVObject> & BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int);
template VatsEffectTarget * BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSGeometrySegmentData * NiPointer<BSGeometrySegmentData>::operator->() const;
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template VatsEffectTarget::GeometrySegmentState & BSTArrayIterator<VatsEffectTarget::GeometrySegmentState>::operator*() const;
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template NiPointer<BSGeometrySegmentData> & BSTArrayIterator<NiPointer<BSGeometrySegmentData>>::operator*() const;
template VatsEffectTarget & BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSGeometrySegmentData & NiPointer<BSGeometrySegmentData>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<VatsEffectTarget::GeometrySegmentState> & BSTArrayIterator<VatsEffectTarget::GeometrySegmentState>::operator++();
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<NiPointer<BSGeometrySegmentData>> & BSTArrayIterator<NiPointer<BSGeometrySegmentData>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &) const;
template VatsEffectTarget * BSTSmartPointerIntrusiveRefCount<VatsEffectTarget>::Acquire(VatsEffectTarget *);
template BSGeometrySegmentData * NiPointer<BSGeometrySegmentData>::Acquire(BSGeometrySegmentData *);
template unsigned int BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::Add(NiPointer<NiAVObject> const &);
template unsigned int BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<32>::Allocate(unsigned int, unsigned int);
template void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<32>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>);
template bool BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSFixedString const &);
template unsigned int BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<32>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<32>::QBuffer();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::QValue() const;
template BSFixedString const & BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<32>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<VatsEffectTarget>::Release(VatsEffectTarget *);
template void NiPointer<BSGeometrySegmentData>::Release(BSGeometrySegmentData *);
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<VatsEffectTarget::GeometrySegmentState> BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<NiPointer<BSGeometrySegmentData>> BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<VatsEffectTarget::GeometrySegmentState> BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<NiPointer<BSGeometrySegmentData>> BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AppendTo<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &) const;
template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>);
#endif
