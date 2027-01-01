// The inline functions and templates of headers that the original's compiler wrote out for BGSAnimationSubGraphDataSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SubgraphIdentifier;
class __declspec(dllexport) IRaceSubGraphDataFunctor;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSScrapArrayAllocator;
#ifdef BETAVERSION
class __declspec(dllexport) BSReadWriteLock;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.local.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#ifdef BETAVERSION
#include "bscore/bsreadwritelock.h"
#endif

template BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::BSTArray(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &);
template BSTSmallArray<BSFixedString, 1>::BSTSmallArray(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &);
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::BSTArray(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &);
template BSTSmallArray<BGSKeyword const *, 1>::BSTSmallArray(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &);
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::AppendTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const;
template unsigned int BSCRC32::CRC<unsigned int>(unsigned int const &, unsigned int);
template unsigned int BSCRC32::CRC<unsigned int>(unsigned int const &, unsigned int, BSIntToType<4>);
template bool CompareArraysIgnoreOrder<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSTSmallArrayHeapAllocator<8>, BSTSmallArrayHeapAllocator<8>>(BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &, BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool CompareArraysIgnoreOrder<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSScrapArrayAllocator, BSTSmallArrayHeapAllocator<8>>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool CompareArraysIgnoreOrder<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>, BSTSmallArrayHeapAllocator<8>>(BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &, BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &);
template bool CompareArraysIgnoreOrder<BGSKeyword const *, BSScrapArrayAllocator, BSTSmallArrayHeapAllocator<8>>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template void BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::ConstructItems<BGSKeyword const *const &>(unsigned int, unsigned int, BGSKeyword const *const &);
template void BSTArray<BSFixedString, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template unsigned int Find<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSTSmallArrayHeapAllocator<8>, unsigned int>(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned int, unsigned int> const &);
template unsigned int Find<unsigned int, BSTSmallArrayHeapAllocator<8>, unsigned int>(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>> const &, unsigned int const &);
template unsigned int Find<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BGSKeyword const *const &, unsigned int, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template unsigned int Find<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BGSKeyword const *const &);
template BSContainer::ForEachResult BSTArray<SubGraphData, BSTArrayHeapAllocator>::ForEach<IRaceSubGraphDataFunctor>(IRaceSubGraphDataFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, unsigned int const &)>(void (&)(unsigned int const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSScrapArray<BGSKeyword const *>::BSScrapArray(unsigned int);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<unsigned int, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::BSTArray(BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &);
template BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<SubGraphData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSKeyword const *>::BSTArrayConstIterator(BGSKeyword const *const *);
template BSTArrayConstIterator<BGSKeyword const *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSKeyword const *> const &);
template BSTArrayConstIterator<SubGraphData>::BSTArrayConstIterator(SubGraphData const *);
template BSTArrayConstIterator<SubGraphData>::BSTArrayConstIterator(BSTArrayConstIterator<SubGraphData> const &);
template BSTArrayConstIterator<RaceSubGraphData>::BSTArrayConstIterator(RaceSubGraphData const *);
template BSTArrayIterator<BGSKeyword const *>::BSTArrayIterator(BGSKeyword const **);
template BSTArrayIterator<BGSKeyword const *>::BSTArrayIterator(BSTArrayIterator<BGSKeyword const *> const &);
template BSTArrayIterator<SubGraphData>::BSTArrayIterator(SubGraphData *);
template BSTArrayIterator<SubGraphData>::BSTArrayIterator(BSTArrayIterator<SubGraphData> const &);
template BSTArrayIterator<RaceSubGraphData>::BSTArrayIterator(RaceSubGraphData *);
template BSTDefaultScatterTable<unsigned int, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned int>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned int, unsigned int>::BSTScatterTableDefaultKVStorage(unsigned int const &, unsigned int const &);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<unsigned int, 2>::BSTSmallArray();
template BSTSmallArray<BGSKeyword const *, 1>::BSTSmallArray(BSTSmallArray<BGSKeyword const *, 1> const &);
template BSTSmallArray<BGSKeyword const *, 1>::BSTSmallArray();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(unsigned int *);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSFixedString *, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<unsigned int, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<SubGraphData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSKeyword const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<SubGraphData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<RaceSubGraphData>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSKeyword const *>::~BSTArrayIterator();
template BSTArrayIterator<SubGraphData>::~BSTArrayIterator();
template BSTArrayIterator<RaceSubGraphData>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned int>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BGSKeyword const *, 1>::~BSTSmallArray();
template BSTArrayIterator<BGSKeyword const *> const & BSTArrayIterator<BGSKeyword const *>::operator=(BSTArrayIterator<BGSKeyword const *> const &);
template BSTArrayIterator<SubGraphData> const & BSTArrayIterator<SubGraphData>::operator=(BSTArrayIterator<SubGraphData> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BGSKeyword const *>::operator!=(BSTArrayConstIterator<BGSKeyword const *> const &) const;
template bool BSTArrayConstIterator<SubGraphData>::operator!=(BSTArrayConstIterator<SubGraphData> const &) const;
template bool BSTArrayConstIterator<RaceSubGraphData>::operator!=(BSTArrayConstIterator<RaceSubGraphData> const &) const;
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template unsigned int & BSTArray<unsigned int, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSKeyword const *const & BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template BGSKeyword const *const & BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template IKeywordFormBase const *const & BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template SubGraphData & BSTArray<SubGraphData, BSTArrayHeapAllocator>::operator[](unsigned int);
template SubGraphData const & BSTArray<SubGraphData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template RaceSubGraphData & BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::operator[](unsigned int);
template RaceSubGraphData const & BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSKeyword const *const & BSTArrayConstIterator<BGSKeyword const *>::operator*() const;
template SubGraphData const & BSTArrayConstIterator<SubGraphData>::operator*() const;
template BGSKeyword const *& BSTArrayIterator<BGSKeyword const *>::operator*() const;
template SubGraphData & BSTArrayIterator<SubGraphData>::operator*() const;
template RaceSubGraphData & BSTArrayIterator<RaceSubGraphData>::operator*() const;
template BSFixedString & BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BGSKeyword const *> & BSTArrayConstIterator<BGSKeyword const *>::operator++();
template BSTArrayConstIterator<SubGraphData> & BSTArrayConstIterator<SubGraphData>::operator++();
template BSTArrayIterator<BGSKeyword const *> & BSTArrayIterator<BGSKeyword const *>::operator++();
template BSTArrayIterator<SubGraphData> & BSTArrayIterator<SubGraphData>::operator++();
template BSTArrayIterator<RaceSubGraphData> & BSTArrayIterator<RaceSubGraphData>::operator++();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<unsigned int, unsigned int>::operator()(unsigned int const &, unsigned int const &) const;
template bool ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>::operator()(BGSKeyword const *const &, BGSKeyword const *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned int const &, unsigned int const &) const;
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::Add(unsigned int const &);
template unsigned int BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::Add(BGSKeyword const *const &);
template unsigned int BSTArray<BSFixedString, BSScrapArrayAllocator>::Add(BSFixedString const &);
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Add(BSFixedString const &);
template unsigned int BSTArray<unsigned int, BSTArrayHeapAllocator>::AddN(unsigned int const &, unsigned int);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<SubGraphData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<SubGraphData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, unsigned int const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::End() const;
template SubGraphData const & BSTArray<SubGraphData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::GetAt(unsigned int const &, unsigned int &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, unsigned int &) const;
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::GetFirst() const;
template SubGraphData & BSTArray<SubGraphData, BSTArrayHeapAllocator>::GetFirst();
template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<BGSKeyword const *>);
template unsigned int BSTArray<SubGraphData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<SubGraphData>);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);
template bool BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<SubGraphData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, unsigned int const &);
template char const * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSFixedString const * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
template unsigned int BSTArray<BSFixedString, BSScrapArrayAllocator>::QAllocSize() const;
template BGSAnimationSubGraphDataSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::QInstancePtr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, unsigned int>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<SubGraphData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BGSKeyword const *>);
template BSTArrayIterator<SubGraphData> BSTArray<SubGraphData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubGraphData>);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::RemoveAt(unsigned int const &, unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, unsigned int &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(unsigned int const &, unsigned int &);
template BSTArrayIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BGSKeyword const *>);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<SubGraphData> BSTArray<SubGraphData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<SubGraphData>);
template void BSTArray<SubGraphData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template bool BSTArray<BSFixedString, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::SetAt(unsigned int const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTArray<SubGraphData, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<SubGraphData, 112>::Swap(SubGraphData *, SubGraphData *);
template BSTArrayConstIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::begin() const;
template BSTArrayIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<SubGraphData> BSTArray<SubGraphData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<SubGraphData> BSTArray<SubGraphData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<RaceSubGraphData> BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::end() const;
template BSTArrayIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BGSKeyword const *> BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<SubGraphData> BSTArray<SubGraphData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<SubGraphData> BSTArray<SubGraphData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<RaceSubGraphData> BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::AppendTo<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>(BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> &) const;
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::AppendTo<BSFixedString, BSTSmallArrayHeapAllocator<8>>(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> &) const;
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::GetFirst();
#endif
