// The inline functions and templates of headers that the original's compiler wrote out for BSScriptStructTypeInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) StructTypeInfo; }

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bssystem/bsfixedstring.h"

template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::CopyKV<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::CopyKV<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::CopyKV<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::CopyKV<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>> const &) const;
template BSScript::StructTypeInfo::StructVar && std::move<BSScript::StructTypeInfo::StructVar &>(BSScript::StructTypeInfo::StructVar &);
template BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar>::BSTArrayConstIterator(BSScript::StructTypeInfo::StructVar const *);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::CopyKV<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>> *);
template BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::~BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar>::~BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar>();
template bool BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar>::operator!=(BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar> const &) const;
template BSScript::StructTypeInfo::StructVar & BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSScript::StructTypeInfo::StructVar const & BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar>::operator*() const;
template BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar> & BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar>::operator++();
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::CopyKV<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::operator()(BSFixedString const &, unsigned int const &) const;
template unsigned int BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::Add(BSScript::StructTypeInfo::StructVar &&);
template unsigned int BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::QContainsKey(BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSFixedString const &) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::Reserve(unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ReserveImpl(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::SetAt(BSFixedString const &, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, unsigned int const &);
template BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar> BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSScript::StructTypeInfo::StructVar> BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>::end() const;
