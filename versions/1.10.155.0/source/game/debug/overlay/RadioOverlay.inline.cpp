// The inline functions and templates of headers that the original's compiler wrote out for RadioOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#endif

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, BSFixedString &) const;
template BSScrapArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>>::BSScrapArray(unsigned int, unsigned int);
template BSStringT<char, 7680, FixedLengthMemoryManagementPol>::BSStringT<char, 7680, FixedLengthMemoryManagementPol>();
template BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, BSFixedString const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>();
template FixedLengthMemoryManagementPol<char, 7680>::FixedLengthMemoryManagementPol<char, 7680>();
template BSStringT<char, 7680, FixedLengthMemoryManagementPol>::~BSStringT<char, 7680, FixedLengthMemoryManagementPol>();
template BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::~BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>();
template BSTDefaultScatterTable<unsigned __int64, BSFixedString>::~BSTDefaultScatterTable<unsigned __int64, BSFixedString>();
template BSTHashMap<unsigned __int64, BSFixedString, BSTDefaultScatterTable>::~BSTHashMap<unsigned __int64, BSFixedString, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>();
template BSTScatterTable<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::~BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>();
template BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template FixedLengthMemoryManagementPol<char, 7680>::~FixedLengthMemoryManagementPol<char, 7680>();
template BSStringT<char, 7680, FixedLengthMemoryManagementPol> & BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 7680>::Allocate(unsigned __int64, char *&);
template void BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, BSFixedString const &);
template void BSStringT<char, 7680, FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *) const;
template void FixedLengthMemoryManagementPol<char, 7680>::Deallocate(char *&);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSStringT<char, 7680, FixedLengthMemoryManagementPol>::Init();
template bool BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSStringT<char, 7680, FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> *);
template bool BSStringT<char, 7680, FixedLengthMemoryManagementPol>::IsEmpty() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, BSFixedString const &);
template unsigned __int64 BSStringT<char, 7680, FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 7680, FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 7680, FixedLengthMemoryManagementPol>::QString() const;
template BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::SetAt(unsigned __int64 const &, BSFixedString const &);
template void BSStringT<char, 7680, FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 7680, FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
#endif
