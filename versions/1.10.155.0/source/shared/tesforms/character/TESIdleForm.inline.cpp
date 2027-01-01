// The inline functions and templates of headers that the original's compiler wrote out for TESIdleForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESIdleForm;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesidleform.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#endif

template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::BSTArrayConstIterator(IDLE_REPLAY_DELAY const *);
template BSTArrayIterator<IDLE_REPLAY_DELAY>::BSTArrayIterator(IDLE_REPLAY_DELAY *);
template ConcreteFormFactory<TESIdleForm, 81>::ConcreteFormFactory(char const *);
template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::~BSTArrayConstIterator();
template BSTArrayIterator<IDLE_REPLAY_DELAY>::~BSTArrayIterator();
template ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory();
template bool BSTArrayConstIterator<IDLE_REPLAY_DELAY>::operator!=(BSTArrayConstIterator<IDLE_REPLAY_DELAY> const &) const;
template IDLE_REPLAY_DELAY & BSTArrayIterator<IDLE_REPLAY_DELAY>::operator*() const;
template BSTArrayIterator<IDLE_REPLAY_DELAY> & BSTArrayIterator<IDLE_REPLAY_DELAY>::operator++();
template TESForm * ConcreteFormFactory<TESIdleForm, 81>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESIdleForm, 81>::GetFormID() const;
template char const * ConcreteFormFactory<TESIdleForm, 81>::GetFormName() const;
template BSTArrayIterator<IDLE_REPLAY_DELAY> BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTArrayIterator<IDLE_REPLAY_DELAY> BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::end();

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<TESIdleForm *>(TESIdleForm *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESIdleForm *>(TESIdleForm *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESIdleForm *const &, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESIdleForm *const &, bool const &)>(void (&)(TESIdleForm *const &, bool const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESIdleForm *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESIdleForm *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScrapScatterTable<TESIdleForm *, bool>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESIdleForm *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::BSTScatterTableDefaultKVStorage(TESIdleForm *const &, bool const &);
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *, TESIdleForm *const &, bool const &);
template BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<TESIdleForm *, bool>::BSTScrapHashMap();
template BSTDefaultScrapScatterTable<TESIdleForm *, bool>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESIdleForm *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<TESIdleForm *, bool>::~BSTScrapHashMap();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *, TESIdleForm *const &, bool const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>::GetAt(TESIdleForm *const &, bool &) const;
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESIdleForm *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESIdleForm *const &, bool &) const;
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<TESIdleForm *>::Hash(TESIdleForm *const &) const;
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESIdleForm *const &, bool const &);
template TESIdleForm *const & BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::QKey() const;
template TESIdleForm *const & BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>::SetAt(TESIdleForm *const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESIdleForm *const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<TESIdleForm *, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
#endif
