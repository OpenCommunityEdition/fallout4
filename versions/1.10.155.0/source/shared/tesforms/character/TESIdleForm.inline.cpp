// The inline functions and templates of headers that the original's compiler wrote out for TESIdleForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESIdleForm;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesidleform.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#endif

template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::BSTArrayConstIterator(IDLE_REPLAY_DELAY const *);
template BSTArrayIterator<IDLE_REPLAY_DELAY>::BSTArrayIterator(IDLE_REPLAY_DELAY *);
template ConcreteFormFactory<TESIdleForm, 81>::ConcreteFormFactory(char const *);
template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::~BSTArrayConstIterator<IDLE_REPLAY_DELAY>();
template BSTArrayIterator<IDLE_REPLAY_DELAY>::~BSTArrayIterator<IDLE_REPLAY_DELAY>();
template ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory<TESIdleForm, 81>();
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
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int, TESIdleForm *const &, bool &) const;
template BSTScatterTableDefaultHashPolicy<TESIdleForm *>::BSTScatterTableDefaultHashPolicy<TESIdleForm *>();
template BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::BSTScatterTableDefaultKVStorage(TESIdleForm *const &, bool const &);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>();
template BSTDefaultScrapScatterTable<TESIdleForm *, bool>::~BSTDefaultScrapScatterTable<TESIdleForm *, bool>();
template BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>::~BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>();
template BSTScatterTableDefaultHashPolicy<TESIdleForm *>::~BSTScatterTableDefaultHashPolicy<TESIdleForm *>();
template BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<TESIdleForm *, bool>::~BSTScrapHashMap<TESIdleForm *, bool>();
template BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *, TESIdleForm *const &, bool const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<TESIdleForm *>::Hash(TESIdleForm *const &) const;
template BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESIdleForm *const &, bool const &);
template TESIdleForm *const & BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::QKey() const;
template TESIdleForm *const & BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTHashMapBase<BSTHashMapTraits<TESIdleForm *, bool, BSTDefaultScrapScatterTable<TESIdleForm *, bool>>>::SetAt(TESIdleForm *const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESIdleForm *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESIdleForm *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<TESIdleForm *, bool, BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
#endif
