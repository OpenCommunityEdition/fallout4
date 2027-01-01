// The inline functions and templates of headers that the original's compiler wrote out for TESLeveledList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CALCED_OBJECT;
struct __declspec(dllexport) LEVELED_OBJECT;
class __declspec(dllexport) TESLeveledList;
class __declspec(dllexport) TESObjectWEAP;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool operator==<BGSKeyword *, unsigned int>(BSTTuple<BGSKeyword *, unsigned int> const &, BSTTuple<BGSKeyword *, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::Add<BGSKeyword *, unsigned int>(BGSKeyword *, unsigned int);
template float BSPow<float>(float, float);
template unsigned int BSCRC32::CRC<TESLeveledList const *>(TESLeveledList const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESLeveledList const *>(TESLeveledList const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESLeveledList const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::ConstructItems<unsigned char const &>(unsigned int, unsigned int, unsigned char const &);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BGSKeyword *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<BGSKeyword *, unsigned int> const &);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BGSKeyword *, unsigned int>(unsigned int, unsigned int, BGSKeyword *, unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::CopyTo<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> &) const;
template unsigned int Find<unsigned char, ArrayEqualFunctor<unsigned char, unsigned char>, BSScrapArrayAllocator, unsigned char>(BSTArray<unsigned char, BSScrapArrayAllocator> const &, unsigned char const &, unsigned int, ArrayEqualFunctor<unsigned char, unsigned char> const &);
template unsigned int Find<BSTTuple<BGSKeyword *, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<BGSKeyword *, unsigned int>, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, BGSKeyword *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<BGSKeyword *, unsigned int> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESGlobal *>(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESLeveledList const *const &, TESGlobal *&) const;
template bool IsInArray<unsigned char, ArrayEqualFunctor<unsigned char, unsigned char>, BSScrapArrayAllocator, unsigned char>(BSTArray<unsigned char, BSScrapArrayAllocator> const &, unsigned char const &, ArrayEqualFunctor<unsigned char, unsigned char> const &);
template bool IsInArray<unsigned char, BSScrapArrayAllocator, unsigned char>(BSTArray<unsigned char, BSScrapArrayAllocator> const &, unsigned char const &);
template void BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESLeveledList const *const &, TESGlobal *const &)>(void (&)(TESLeveledList const *const &, TESGlobal *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESLeveledList const *const &, TESGlobal *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESLeveledList const *const &, TESGlobal *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSScrapArray<unsigned char>::BSScrapArray();
template BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>>::BSScrapArray(BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>> const &);
template BSTArray<unsigned char, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::BSTArray(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &);
template BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>::BSTDefaultScatterTable();
template BSTHashMap<TESLeveledList const *, TESGlobal *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESLeveledList const *, TESGlobal *, BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>>>::BSTHashMapBase();
template BSTScatterTable<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESLeveledList const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESLeveledList const *, TESGlobal *>::BSTScatterTableDefaultKVStorage(TESLeveledList const *const &, TESGlobal *const &);
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, TESLeveledList const *const &, TESGlobal *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTTuple<BGSKeyword *, unsigned int>::BSTTuple(BSTTuple<BGSKeyword *, unsigned int> const &);
template BSTTuple<BGSKeyword *, unsigned int>::BSTTuple();
template BSTArray<unsigned char, BSScrapArrayAllocator>::~BSTArray();
template BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>::~BSTDefaultScatterTable();
template BSTHashMap<TESLeveledList const *, TESGlobal *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESLeveledList const *, TESGlobal *, BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>>>::~BSTHashMapBase();
template BSTScatterTable<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESLeveledList const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(TESGlobal *const &);
template unsigned char const & BSTArray<unsigned char, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BGSKeyword *, unsigned int> & BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template CALCED_OBJECT const & BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BGSKeyword *, unsigned int> const & BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> & BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>>::operator++();
template bool ArrayEqualFunctor<unsigned char, unsigned char>::operator()(unsigned char const &, unsigned char const &) const;
template bool ArrayEqualFunctor<BSTTuple<BGSKeyword *, unsigned int>, BSTTuple<BGSKeyword *, unsigned int>>::operator()(BSTTuple<BGSKeyword *, unsigned int> const &, BSTTuple<BGSKeyword *, unsigned int> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESLeveledList const *const &, TESGlobal *const &) const;
template unsigned int BSTArray<unsigned char, BSScrapArrayAllocator>::Add(unsigned char const &);
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword *, unsigned int> const &);
template unsigned int BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::Add(CALCED_OBJECT const &);
template unsigned int BSTArray<unsigned char, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<unsigned char, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, TESLeveledList const *const &, TESGlobal *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESLeveledList const *, TESGlobal *, BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>>>::GetAt(TESLeveledList const *const &, TESGlobal *&) const;
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESLeveledList const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESLeveledList const *const &, TESGlobal *&) const;
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<TESLeveledList const *>::Hash(TESLeveledList const *const &) const;
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESLeveledList const *const &, TESGlobal *const &);
template unsigned int BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::QAllocSize() const;
template TESLeveledList const *const & BSTScatterTableDefaultKVStorage<TESLeveledList const *, TESGlobal *>::QKey() const;
template TESLeveledList const *const & BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * (TESLeveledList::*)() const, &TESLeveledList::QKeywordChanceData>;
template BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template TESGlobal *const & BSTScatterTableDefaultKVStorage<TESLeveledList const *, TESGlobal *>::QValue() const;
template TESGlobal *const & BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<TESLeveledList const *, TESGlobal *, BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>>>::Remove(TESLeveledList const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESLeveledList const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESLeveledList const *const &);
template void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::RemoveLast();
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESLeveledList const *, TESGlobal *, BSTDefaultScatterTable<TESLeveledList const *, TESGlobal *>>>::SetAt(TESLeveledList const *const &, TESGlobal *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESLeveledList const *const &, TESGlobal *const &);
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLeveledList const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESLeveledList const *, TESGlobal *>::SetValue(TESGlobal *const &);
template void BSTScatterTableEntry<TESLeveledList const *, TESGlobal *, ::BSTScatterTableDefaultKVStorage>::SetValue(TESGlobal *const &);
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::end() const;
template struct Emit<float (*)(float), &floor>;
template struct Emit<float (*)(float, float), &pow>;

#ifdef BETAVERSION
template bool CompareArrays<BSTTuple<BGSKeyword *, unsigned int>, ArrayEqualFunctor<BSTTuple<BGSKeyword *, unsigned int>, BSTTuple<BGSKeyword *, unsigned int>>, BSScrapArrayAllocator, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, ArrayEqualFunctor<BSTTuple<BGSKeyword *, unsigned int>, BSTTuple<BGSKeyword *, unsigned int>> const &);
template bool CompareArrays<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &, BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator> const &);
#endif
