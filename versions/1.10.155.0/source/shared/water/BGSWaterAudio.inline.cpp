// The inline functions and templates of headers that the original's compiler wrote out for BGSWaterAudio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSoundCategory;
class __declspec(dllexport) TESWaterForm;

#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/water/bgswateraudio.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *, unsigned int, NiNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::ConstructItems<BSSoundHandle const &>(unsigned int, unsigned int, BSSoundHandle const &);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> const *, unsigned int, NiNode *const &, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiNode *const &, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *const &)>(void (&)(NiNode *const &, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *const &), bool);
template BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<108> *);
template BSTArrayConstIterator<BSSoundHandle>::BSTArrayConstIterator(BSSoundHandle const *);
template BSTArrayConstIterator<NiPoint3>::BSTArrayConstIterator(BSTArrayConstIterator<NiPoint3> const &);
template BSTArrayIterator<BSSoundHandle>::BSTArrayIterator(BSSoundHandle *);
template BSTArrayIterator<NiPoint3>::BSTArrayIterator(NiPoint3 *);
template BSTArrayIterator<NiPoint3>::BSTArrayIterator(BSTArrayIterator<NiPoint3> const &);
template BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>::BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>();
template BSTHashMap<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable>::BSTHashMap<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>>>::BSTHashMapBase<BSTHashMapTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>>>();
template BSTScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>();
template BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<NiPoint3, 9>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<108>::BSTSmallArrayHeapAllocator();
template BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSSoundHandle>::~BSTArrayConstIterator();
template BSTArrayIterator<BSSoundHandle>::~BSTArrayIterator();
template BSTArrayIterator<NiPoint3>::~BSTArrayIterator();
template BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>::~BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>();
template BSTHashMap<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable>::~BSTHashMap<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>>>::~BSTHashMapBase<BSTHashMapTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>>>();
template BSTScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>();
template BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::~BSTSingletonSDMOpStaticBuffer();
template BSTArrayIterator<NiPoint3> const & BSTArrayIterator<NiPoint3>::operator=(BSTArrayIterator<NiPoint3> const &);
template bool BSTArrayConstIterator<BSSoundHandle>::operator!=(BSTArrayConstIterator<BSSoundHandle> const &) const;
template unsigned int BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::Add(BSSoundHandle const &);
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::Add(NiPoint3 const &);
template unsigned int BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<108>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<108>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::GetIndex(BSTArrayIterator<NiPoint3>);
template BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTSmallArrayHeapAllocator<108>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<108>::QBuffer();
template BGSWaterAudio *& BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::QInstancePtr();
template NiNode *const & BSTScatterTableDefaultKVStorage<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>::QKey() const;
template NiNode *const & BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>::QValue() const;
template BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>>>::Remove(NiNode *const &);
template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::RemoveAt(BSTArrayIterator<NiPoint3>);
template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::RemoveFast(BSTArrayIterator<NiPoint3>);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(NiNode *const &);
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::SetAllocSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *>::SetValue(BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *, BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *const &);
template BSTArrayIterator<BSSoundHandle> BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::begin();
template BSTArrayIterator<BSSoundHandle> BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::end();
