// The inline functions and templates of headers that the original's compiler wrote out for BGSCollisionLayer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscollisionlayer.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template BSScrapArray<BGSCollisionLayer *>::BSScrapArray(BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator> const &);
template BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::BSTArray(BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator> const &);
template void BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::ConstructItems<BGSCollisionLayer *const &>(unsigned int, unsigned int, BGSCollisionLayer *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSCollisionLayer *>(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BGSCollisionLayer *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BGSCollisionLayer *const &)>(void (&)(unsigned int const &, BGSCollisionLayer *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BGSCollisionLayer *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BGSCollisionLayer *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BGSCollisionLayer *&& std::move<BGSCollisionLayer *&>(BGSCollisionLayer *&);
template BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSCollisionLayer *>::BSTArrayConstIterator(BGSCollisionLayer *const *);
template BSTDefaultScatterTable<unsigned int, BGSCollisionLayer *>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BGSCollisionLayer *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCollisionLayer *, BSTDefaultScatterTable<unsigned int, BGSCollisionLayer *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, BGSCollisionLayer *>::BSTScatterTableDefaultKVStorage(unsigned int const &, BGSCollisionLayer *const &);
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BGSCollisionLayer *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template ConcreteFormFactory<BGSCollisionLayer, 136>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSCollisionLayer *>::~BSTArrayConstIterator();
template BSTDefaultScatterTable<unsigned int, BGSCollisionLayer *>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BGSCollisionLayer *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCollisionLayer *, BSTDefaultScatterTable<unsigned int, BGSCollisionLayer *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::~ConcreteObjectFormFactory();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSCollisionLayer *const &);
template bool BSTArrayConstIterator<BGSCollisionLayer *>::operator!=(BSTArrayConstIterator<BGSCollisionLayer *> const &) const;
template BGSCollisionLayer *& BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSCollisionLayer *& BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSCollisionLayer *const & BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSCollisionLayer *const & BSTArrayConstIterator<BGSCollisionLayer *>::operator*() const;
template BSTArrayConstIterator<BGSCollisionLayer *> & BSTArrayConstIterator<BGSCollisionLayer *>::operator++();
template unsigned int BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::Add(BGSCollisionLayer *const &);
template unsigned int BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::Add(BGSCollisionLayer *&&);
template unsigned int BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BGSCollisionLayer *const &);
template TESForm * ConcreteFormFactory<BGSCollisionLayer, 136>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCollisionLayer *, BSTDefaultScatterTable<unsigned int, BGSCollisionLayer *>>>::GetAt(unsigned int const &, BGSCollisionLayer *&) const;
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BGSCollisionLayer *&) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSCollisionLayer, 136>::GetFormID() const;
template char const * ConcreteFormFactory<BGSCollisionLayer, 136>::GetFormName() const;
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::GetObjectType() const;
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BGSCollisionLayer *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BGSCollisionLayer *const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BGSCollisionLayer *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSCollisionLayer *const & BSTScatterTableDefaultKVStorage<unsigned int, BGSCollisionLayer *>::QValue() const;
template BGSCollisionLayer *const & BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCollisionLayer *, BSTDefaultScatterTable<unsigned int, BGSCollisionLayer *>>>::SetAt(unsigned int const &, BGSCollisionLayer *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BGSCollisionLayer *const &);
template bool BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BGSCollisionLayer *>::SetValue(BGSCollisionLayer *const &);
template void BSTScatterTableEntry<unsigned int, BGSCollisionLayer *, ::BSTScatterTableDefaultKVStorage>::SetValue(BGSCollisionLayer *const &);
template BSTArrayConstIterator<BGSCollisionLayer *> BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSCollisionLayer *> BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator>::end() const;
