// The inline functions and templates of headers that the original's compiler wrote out for TESObjectARMA.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESRace;

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/tesobjectarma.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BIPED_MODEL>(BIPED_MODEL &);
template bool TESFile::GetChunkDataStruct<OBJ_ARMA>(OBJ_ARMA &);
template TESRace *&& std::move<TESRace *&>(TESRace *&);
template BSTArray<TESRace *, BSTArrayHeapAllocator>::BSTArray<TESRace *, BSTArrayHeapAllocator>();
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
template BSTArray<TESRace *, BSTArrayHeapAllocator>::~BSTArray<TESRace *, BSTArrayHeapAllocator>();
template ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory<TESObjectARMA, 105>();
template ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::~ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>();
template TESRace *& BSTArray<TESRace *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<TESRace *, BSTArrayHeapAllocator>::Add(TESRace *&&);
template unsigned int BSTArray<TESRace *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<TESRace *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, NiPoint3 const &);
template TESForm * ConcreteFormFactory<TESObjectARMA, 105>::Create();
template void BSTArray<TESRace *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESObjectARMA, 105>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectARMA, 105>::GetFormName() const;
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::GetObjectType() const;
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<TESRace *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<TESRace *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>::SetAt(BSFixedString const &, NiPoint3 const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, NiPoint3 const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, NiPoint3>::SetValue(NiPoint3 const &);
template void BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage>::SetValue(NiPoint3 const &);
