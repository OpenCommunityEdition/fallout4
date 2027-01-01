// The inline functions and templates of headers that the original's compiler wrote out for BGSKeyword.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsattractionrule.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template unsigned int AddUnique<BGSKeyword *, BSTArrayHeapAllocator>(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> &, BGSKeyword *const &);
template unsigned int BSCRC32::CRC<BGSKeyword const *>(BGSKeyword const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSKeyword const *>(BGSKeyword const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> *, unsigned int, BGSKeyword const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::ConstructItems<BGSKeyword *const &>(unsigned int, unsigned int, BGSKeyword *const &);
template unsigned int Find<BGSKeyword *, ArrayEqualFunctor<BGSKeyword *, BGSKeyword *>, BSTArrayHeapAllocator, BGSKeyword *>(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> const &, BGSKeyword *const &, unsigned int, ArrayEqualFunctor<BGSKeyword *, BGSKeyword *> const &);
template unsigned int Find<BGSKeyword *, ArrayEqualFunctor<BGSKeyword *, BGSKeyword const *>, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, unsigned int, ArrayEqualFunctor<BGSKeyword *, BGSKeyword const *> const &);
template unsigned int Find<BGSKeyword *, BSTArrayHeapAllocator, BGSKeyword *>(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> const &, BGSKeyword *const &);
template unsigned int Find<BGSKeyword *, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> const &, BGSKeyword const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSAttractionRule *>(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword const *const &, BGSAttractionRule *&) const;
template bool TESForm::InitItemT<BGSAttractionRule>(BGSAttractionRule *&, unsigned int &);
template bool TESForm::InitItemT<BGSAttractionRule>(BGSAttractionRule *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSAttractionRule, TESForm::DefaultFormIDResolver<BGSAttractionRule>>(BGSAttractionRule *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSKeyword const *const &, BGSAttractionRule *const &)>(void (&)(BGSKeyword const *const &, BGSAttractionRule *const &), bool);
template BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>::BSTDefaultScatterTable();
template BSTHashMap<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>>>::BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>>>();
template BSTScatterTable<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSKeyword const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>();
template ConcreteFormFactory<BGSKeyword, 4>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>::~BSTDefaultScatterTable();
template BSTHashMap<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>>>::~BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>>>();
template BSTScatterTable<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSKeyword const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>();
template ConcreteFormFactory<BGSKeyword, 4>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>::~ConcreteObjectFormFactory();
template BGSKeyword *const & BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BGSKeyword *, BGSKeyword const *>::operator()(BGSKeyword *const &, BGSKeyword const *const &) const;
template BGSAttractionRule * TESForm::DefaultFormIDResolver<BGSAttractionRule>::operator()(unsigned int &);
template unsigned int BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::Add(BGSKeyword *const &);
template unsigned int BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSKeyword *const & BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSKeyword, 4>::GetFormID() const;
template char const * ConcreteFormFactory<BGSKeyword, 4>::GetFormName() const;
template BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSKeyword, 4, 70, 4>::GetObjectType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSKeyword const *>::Hash(BGSKeyword const *const &) const;
template BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> *);
template BGSKeyword const *const & BSTScatterTableDefaultKVStorage<BGSKeyword const *, BGSAttractionRule *>::QKey() const;
template BGSKeyword const *const & BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSAttractionRule *const & BSTScatterTableDefaultKVStorage<BGSKeyword const *, BGSAttractionRule *>::QValue() const;
template BGSAttractionRule *const & BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, BGSAttractionRule *, BSTDefaultScatterTable<BGSKeyword const *, BGSAttractionRule *>>>::Remove(BGSKeyword const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSKeyword const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSKeyword const *, BGSAttractionRule *>::SetValue(BGSAttractionRule *const &);
template void BSTScatterTableEntry<BGSKeyword const *, BGSAttractionRule *, BSTScatterTableDefaultKVStorage>::SetValue(BGSAttractionRule *const &);
