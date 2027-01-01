// The inline functions and templates of headers that the original's compiler wrote out for TESWorldSpace.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesworldspace.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSLocation *>(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BGSLocation *&) const;
template bool TESFile::GetChunkDataStruct<TESWorldSpace::ShortPoint>(TESWorldSpace::ShortPoint &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BGSLocation *const &)>(void (&)(unsigned int const &, BGSLocation *const &), bool);
template BSScrapArray<NiPoint3>::BSScrapArray<NiPoint3>();
template BSTArray<NiPoint3, BSScrapArrayAllocator>::BSTArray<NiPoint3, BSScrapArrayAllocator>();
template BSTDefaultScatterTable<unsigned int, BGSLocation *>::BSTDefaultScatterTable<unsigned int, BGSLocation *>();
template BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable>::BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>();
template BSTScatterTable<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<int>::BSTScatterTableDefaultHashPolicy<int>();
template BSTScatterTableDefaultKVStorage<unsigned int, BGSLocation *>::BSTScatterTableDefaultKVStorage(unsigned int const &, BGSLocation *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template ConcreteFormFactory<TESWorldSpace, 74>::ConcreteFormFactory(char const *);
template NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::NiTMapBase(unsigned int);
template BSTArray<NiPoint3, BSScrapArrayAllocator>::~BSTArray<NiPoint3, BSScrapArrayAllocator>();
template BSTDefaultScatterTable<unsigned int, BGSLocation *>::~BSTDefaultScatterTable<unsigned int, BGSLocation *>();
template BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>();
template BSTScatterTable<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<int>::~BSTScatterTableDefaultHashPolicy<int>();
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory<TESWorldSpace, 74>();
template NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *>::~NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *>();
template NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::~NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>();
template NiPoint3 & BSTArray<NiPoint3, BSScrapArrayAllocator>::operator[](unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, BGSLocation *const &) const;
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void * DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>::Allocate();
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::Clear(bool);
template void NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::ClearValue(NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *, unsigned int const &, BGSLocation *const &);
template TESForm * ConcreteFormFactory<TESWorldSpace, 74>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *) const;
template void DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>::Deallocate(void *);
template void NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *>::DeleteItem(NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::GetAt(unsigned int const &, BGSLocation *&) const;
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::GetAt(TESFile *, TESWorldSpace::OFFSET_DATA *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BGSLocation *&) const;
template void * NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::GetFirstPos() const;
template ENUM_FORM_ID ConcreteFormFactory<TESWorldSpace, 74>::GetFormID() const;
template char const * ConcreteFormFactory<TESWorldSpace, 74>::GetFormName() const;
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *);
template void NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::GetNext(void *&, TESFile *&, TESWorldSpace::OFFSET_DATA *&) const;
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *);
template bool NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::IsKeysEqual(TESFile *, TESFile *) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::KeyToHashIndex(TESFile *) const;
template NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *> * NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BGSLocation *const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BGSLocation *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSLocation *const & BSTScatterTableDefaultKVStorage<unsigned int, BGSLocation *>::QValue() const;
template BGSLocation *const & BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::RemoveAll();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::SetAt(unsigned int const &, BGSLocation *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage> *);
template void NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::SetAt(TESFile *, TESWorldSpace::OFFSET_DATA *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BGSLocation *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BGSLocation *>::SetValue(BGSLocation *const &);
template void BSTScatterTableEntry<unsigned int, BGSLocation *, BSTScatterTableDefaultKVStorage>::SetValue(BGSLocation *const &);
template void NiTMapBase<DFALL<NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *>>, TESFile *, TESWorldSpace::OFFSET_DATA *>::SetValue(NiTMapItem<TESFile *, TESWorldSpace::OFFSET_DATA *> *, TESFile *, TESWorldSpace::OFFSET_DATA *);
