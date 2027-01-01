// The inline functions and templates of headers that the original's compiler wrote out for TESObjectARMA.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectarma.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template BSTDefaultScatterTable<BSFixedString, NiPoint3>::BSTDefaultScatterTable<BSFixedString, NiPoint3>();
template BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>::BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>();
template BSTScatterTable<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, NiPoint3>::BSTScatterTableDefaultKVStorage(BSFixedString const &, NiPoint3 const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>();
template ConcreteFormFactory<TESObjectARMA, 105>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory<TESObjectARMA, 105>();
template ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::~ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>();
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, NiPoint3 const &);
template TESForm * ConcreteFormFactory<TESObjectARMA, 105>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectARMA, 105>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectARMA, 105>::GetFormName() const;
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::GetObjectType() const;
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>::SetAt(BSFixedString const &, NiPoint3 const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, NiPoint3 const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, NiPoint3>::SetValue(NiPoint3 const &);
template void BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>::SetValue(NiPoint3 const &);
