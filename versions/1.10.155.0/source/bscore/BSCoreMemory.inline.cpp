// The inline functions and templates of headers that the original's compiler wrote out for BSCoreMemory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bststatichashmap.h"
#endif

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int);
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int, BSIntToType<8>);
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::AlwaysMatchFunctor>(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::AlwaysMatchFunctor &);
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::KillTable<void (void const *const &, PlatformVirtualAllocLog const &)>(void (&)(void const *const &, PlatformVirtualAllocLog const &), bool);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, PlatformVirtualAllocLog const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::NoOpPreviousValueFunctor>(void const *const &, PlatformVirtualAllocLog const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template BSTHashMap<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
#endif
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::BSTHashMapBase();
#endif
#ifndef BETAVERSION
template BSTScatterTable<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator, 4096>::BSTScatterTable();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::BSTScatterTableBase();
#endif
template BSTScatterTableDefaultHashPolicy<void const *>::BSTScatterTableDefaultHashPolicy();
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<void const *, PlatformVirtualAllocLog>::BSTScatterTableDefaultKVStorage(void const *const &, PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, void const *const &, PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::BSTScatterTableKernel();
#endif
#ifndef BETAVERSION
template BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>::ScatterTableType();
#endif
#ifndef BETAVERSION
template BSTHashMap<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
#endif
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::~BSTHashMapBase();
#endif
#ifndef BETAVERSION
template BSTScatterTable<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator, 4096>::~BSTScatterTable();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::~BSTScatterTableBase();
#endif
template BSTScatterTableDefaultHashPolicy<void const *>::~BSTScatterTableDefaultHashPolicy();
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
#endif
#ifndef BETAVERSION
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::~BSTScatterTableKernel();
#endif
#ifndef BETAVERSION
template BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>::~ScatterTableType();
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::NoOpPreviousValueFunctor::operator=(PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::AlwaysMatchFunctor::operator()(void const *const &, PlatformVirtualAllocLog const &) const;
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>, 4096>::Allocate(unsigned int) const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstructEntry(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, void const *const &, PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template void StaticAllocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>, 4096>::Deallocate(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *) const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::DestructEntry(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *);
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetNewEntry(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *);
#endif
template unsigned int BSTScatterTableDefaultHashPolicy<void const *>::Hash(void const *const &) const;
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::HashToEntry(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
#endif
#ifndef BETAVERSION
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::HashToIndex(unsigned int) const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::InitializeTable(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *);
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::NoOpFunctor(void const *const &, PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template void const *const & BSTScatterTableDefaultKVStorage<void const *, PlatformVirtualAllocLog>::QKey() const;
#endif
#ifndef BETAVERSION
template void const *const & BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>::QKey() const;
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::QTerminatorAddr();
#endif
#ifndef BETAVERSION
template PlatformVirtualAllocLog const & BSTScatterTableDefaultKVStorage<void const *, PlatformVirtualAllocLog>::QValue() const;
#endif
#ifndef BETAVERSION
template PlatformVirtualAllocLog const & BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>::QValue() const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Rehash();
#endif
#ifndef BETAVERSION
template bool BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::Remove(void const *const &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Remove(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::RemoveImpl(void const *const &);
#endif
#ifndef BETAVERSION
template bool BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::SetAt(void const *const &, PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::SetAt(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::SetAtImpl(void const *const &, PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::SetTableCounters(unsigned int);
#endif
#ifndef BETAVERSION
template void BSTScatterTableDefaultKVStorage<void const *, PlatformVirtualAllocLog>::SetValue(PlatformVirtualAllocLog const &);
#endif
#ifndef BETAVERSION
template void BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>::SetValue(PlatformVirtualAllocLog const &);
#endif
#endif
