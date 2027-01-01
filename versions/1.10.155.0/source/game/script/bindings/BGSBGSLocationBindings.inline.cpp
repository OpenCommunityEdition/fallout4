// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSLocationBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLocation;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "shared/tesforms/world/bgslocation.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSLocation *const &, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSLocation *const &, bool const &)>(void (&)(BGSLocation *const &, bool const &), bool);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[40]>(char const (&)[40], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[46]>(char const (&)[46], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::ArrayWrapper<BGSLocation *>::ReplaceArray<BSScrapArrayAllocator>(BSTArray<BGSLocation *, BSScrapArrayAllocator> const &, BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<BGSLocation *>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<BGSLocation *>::ArrayWrapper(BSScript::ArrayWrapper<BGSLocation *> const &);
template BSTDefaultScatterTable<BGSLocation *, bool>::BSTDefaultScatterTable();
template BSTHashMap<BGSLocation *, bool, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSLocation *, bool, BSTDefaultScatterTable<BGSLocation *, bool>>>::BSTHashMapBase<BSTHashMapTraits<BGSLocation *, bool, BSTDefaultScatterTable<BGSLocation *, bool>>>();
template BSTScatterTable<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTDefaultScatterTable<BGSLocation *, bool>::~BSTDefaultScatterTable();
template BSTHashMap<BGSLocation *, bool, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSLocation *, bool, BSTDefaultScatterTable<BGSLocation *, bool>>>::~BSTHashMapBase<BSTHashMapTraits<BGSLocation *, bool, BSTDefaultScatterTable<BGSLocation *, bool>>>();
template BSTScatterTable<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> *);
template bool BSScript::SelfTraits<BGSLocation>::IsValid(BGSLocation *&);
template BGSLocation *const & BSTScatterTableDefaultKVStorage<BGSLocation *, bool>::QKey() const;
template BGSLocation *const & BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BGSLocation *, bool, BSTDefaultScatterTable<BGSLocation *, bool>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSScript::TypeInfo BSScript::ArrayWrapper<BGSLocation *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool const & BSTScatterTableDefaultKVStorage<BGSLocation *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>::QValue() const;
template BSScript::Variable BSScript::ArrayWrapper<BGSLocation *>::QVariable() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSLocation *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<BGSLocation *, bool, BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template BGSLocation * BSScript::SelfTraits<BGSLocation>::TypeToPointer(BGSLocation *&);
