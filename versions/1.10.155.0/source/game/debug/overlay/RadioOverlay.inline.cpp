// The inline functions and templates of headers that the original's compiler wrote out for RadioOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, BSFixedString &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, BSFixedString const &)>(void (&)(unsigned __int64 const &, BSFixedString const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#ifndef BETAVERSION
template BSScrapArray<RadioManager::ReceiverDebugData>::BSScrapArray();
#endif
#ifndef BETAVERSION
template BSScrapArray<RadioManager::TransmitterDebugData>::BSScrapArray();
#endif
template BSScrapArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>>::BSScrapArray(unsigned int, unsigned int);
template BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::BSStringT();
#ifndef BETAVERSION
template BSTArray<RadioManager::ReceiverDebugData, BSScrapArrayAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArray<RadioManager::TransmitterDebugData, BSScrapArrayAllocator>::BSTArray();
#endif
template BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTDefaultScatterTable<unsigned __int64, BSFixedString>::BSTDefaultScatterTable();
template BSTHashMap<unsigned __int64, BSFixedString, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::BSTHashMapBase();
template BSTScatterTable<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, BSFixedString const &);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, BSFixedString const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template FixedLengthMemoryManagementPol<char, 7680>::FixedLengthMemoryManagementPol();
template BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::~BSStringT();
#ifndef BETAVERSION
template BSTArray<RadioManager::ReceiverDebugData, BSScrapArrayAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArray<RadioManager::TransmitterDebugData, BSScrapArrayAllocator>::~BSTArray();
#endif
template BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::~BSTArray();
template BSTDefaultScatterTable<unsigned __int64, BSFixedString>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned __int64, BSFixedString, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template FixedLengthMemoryManagementPol<char, 7680>::~FixedLengthMemoryManagementPol();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
#ifndef BETAVERSION
template RadioManager::ReceiverDebugData & BSTArray<RadioManager::ReceiverDebugData, BSScrapArrayAllocator>::operator[](unsigned int);
#endif
#ifndef BETAVERSION
template RadioManager::TransmitterDebugData & BSTArray<RadioManager::TransmitterDebugData, BSScrapArrayAllocator>::operator[](unsigned int);
#endif
template BSStringT<char, 7680, ::FixedLengthMemoryManagementPol> & BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSStringT<char, 7680, ::FixedLengthMemoryManagementPol> & BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 7680>::Allocate(unsigned __int64, char *&);
#ifndef BETAVERSION
template void BSTArray<RadioManager::ReceiverDebugData, BSScrapArrayAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<RadioManager::TransmitterDebugData, BSScrapArrayAllocator>::Clear(bool);
#endif
template void BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, BSFixedString const &);
template void BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void FixedLengthMemoryManagementPol<char, 7680>::Deallocate(char *&);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
#ifndef BETAVERSION
template void BSTArray<RadioManager::ReceiverDebugData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTArray<RadioManager::TransmitterDebugData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif
template void BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::GetAt(unsigned __int64 const &, BSFixedString &) const;
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned __int64 const &, BSFixedString &) const;
template struct Emit<const char * (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetDebugID>;
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::IsEmpty() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, BSFixedString const &);
template unsigned __int64 BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::QString() const;
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::SetAt(unsigned __int64 const &, BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, BSFixedString const &);
template void BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 7680, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
#ifndef BETAVERSION
template void BSTArray<RadioManager::ReceiverDebugData, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTArray<RadioManager::TransmitterDebugData, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTArrayInternal::SwapItems<RadioManager::ReceiverDebugData, 32>::Swap(RadioManager::ReceiverDebugData *, RadioManager::ReceiverDebugData *);
#endif
#ifndef BETAVERSION
template void BSTArrayInternal::SwapItems<RadioManager::TransmitterDebugData, 16>::Swap(RadioManager::TransmitterDebugData *, RadioManager::TransmitterDebugData *);
#endif
#endif
