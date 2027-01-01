// The inline functions and templates of headers that the original's compiler wrote out for TexturesOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#endif

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<void *>(void *const &, unsigned int);
template unsigned int BSCRC32::CRC<void *>(void *const &, unsigned int, BSIntToType<8>);
template void BSTArray<NiTexture *, BSTArrayHeapAllocator>::ConstructItems<NiTexture *const &>(unsigned int, unsigned int, NiTexture *const &);
template BSTArray<NiTexture *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTDefaultScatterTable<void *, NiTexture *>::BSTDefaultScatterTable(unsigned int);
template BSTHashMap<void *, NiTexture *, BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<void *, NiTexture *, BSTDefaultScatterTable<void *, NiTexture *>>>::BSTHashMapBase(unsigned int);
template BSTScatterTable<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTableDefaultHashPolicy<void *>::BSTScatterTableDefaultHashPolicy<void *>();
template BSTScatterTableDefaultKVStorage<void *, NiTexture *>::BSTScatterTableDefaultKVStorage(void *const &, NiTexture *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>();
template BSTArray<NiTexture *, BSTArrayHeapAllocator>::~BSTArray<NiTexture *, BSTArrayHeapAllocator>();
template BSTDefaultScatterTable<void *, NiTexture *>::~BSTDefaultScatterTable<void *, NiTexture *>();
template BSTHashMap<void *, NiTexture *, BSTDefaultScatterTable>::~BSTHashMap<void *, NiTexture *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<void *, NiTexture *, BSTDefaultScatterTable<void *, NiTexture *>>>::~BSTHashMapBase<BSTHashMapTraits<void *, NiTexture *, BSTDefaultScatterTable<void *, NiTexture *>>>();
template BSTScatterTable<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableDefaultHashPolicy<void *>::~BSTScatterTableDefaultHashPolicy<void *>();
template BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template bool BSTScatterTableBase<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template NiTexture *& BSTArray<NiTexture *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiTexture *const & BSTArray<NiTexture *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<NiTexture *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *, void *const &, NiTexture *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiTexture *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<void *>::Hash(void *const &) const;
template BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<NiTexture *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<NiTexture *, BSTArrayHeapAllocator>::Insert(unsigned int, NiTexture *const &);
template bool BSTArray<NiTexture *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(void *const &, NiTexture *const &);
template unsigned int BSTArray<NiTexture *, BSTArrayHeapAllocator>::QAllocSize() const;
template void *const & BSTScatterTableDefaultKVStorage<void *, NiTexture *>::QKey() const;
template void *const & BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiTexture *const & BSTScatterTableDefaultKVStorage<void *, NiTexture *>::QValue() const;
template NiTexture *const & BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTArray<NiTexture *, BSTArrayHeapAllocator>::RemoveLast();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<void *, NiTexture *, BSTDefaultScatterTable<void *, NiTexture *>>>::SetAt(void *const &, NiTexture *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, NiTexture *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<void *, NiTexture *>::SetValue(NiTexture *const &);
template void BSTScatterTableEntry<void *, NiTexture *, BSTScatterTableDefaultKVStorage>::SetValue(NiTexture *const &);
#endif
