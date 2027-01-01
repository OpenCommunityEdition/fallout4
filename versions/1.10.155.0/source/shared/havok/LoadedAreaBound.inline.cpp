// The inline functions and templates of headers that the original's compiler wrote out for LoadedAreaBound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"

template void BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::KillTable<void (hknpBodyId const &, hknpBodyId const &)>(void (&)(hknpBodyId const &, hknpBodyId const &), bool);
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::append<hknpBodyId>(hkArrayBase<hknpBodyId> const &);
template void hkArrayUtil::constructWithArray<hknpBodyId>(hknpBodyId *, int, hknpBodyId const *, hkTrait::TraitBool<0>);
template BSTTuple<hknpBodyId, hknpBodyId> && std::move<BSTTuple<hknpBodyId, hknpBodyId> &>(BSTTuple<hknpBodyId, hknpBodyId> &);
template BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTScatterTable<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>();
template BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>::BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>();
template BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>();
template BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::BSTSetKeyValuePolicy(hknpBodyId const &, hknpBodyId const &);
template BSTTuple<hknpBodyId, hknpBodyId>::BSTTuple(BSTTuple<hknpBodyId, hknpBodyId> &&);
template BSTTuple<hknpBodyId, hknpBodyId>::BSTTuple(hknpBodyId const &, hknpBodyId const &);
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::hkHandle(int);
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> const *);
template BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>();
template BSTScatterTable<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>::~BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>();
template BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::~BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>();
template BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::~BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTTuple<hknpBodyId, hknpBodyId> & BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hknpBodyId & hkArrayBase<hknpBodyId>::operator[](int);
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template unsigned int BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::Add(BSTTuple<hknpBodyId, hknpBodyId> &&);
template bool BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElement(hknpBodyId const &);
template unsigned int BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *, hknpBodyId const &, hknpBodyId const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *);
template void BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> const *);
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(hknpBodyId const &, hknpBodyId const &);
template hknpBodyId const & BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>::QKey() const;
template hknpBodyId const & BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::QKey() const;
template unsigned int BSTSetBase<BSTSetTraits<hknpBodyId, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template hknpBodyId const & BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>::QValue() const;
template hknpBodyId const & BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::Rehash();
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(hknpBodyId const &, hknpBodyId const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy>::SetValue(hknpBodyId const &);
template void BSTSetKeyValuePolicy<hknpBodyId, hknpBodyId>::SetValue(hknpBodyId const &);
template hkResult hkArrayBase<hknpBodyId>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::append(hknpBodyId const *, int);
template hknpBodyId const * hkArrayBase<hknpBodyId>::begin() const;
