// The inline functions and templates of headers that the original's compiler wrote out for BGSConstructibleObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESCondition;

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
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template unsigned int BSCRC32::CRC<BGSConstructibleObject const *>(BGSConstructibleObject const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSConstructibleObject const *>(BGSConstructibleObject const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSConstructibleObject const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template unsigned int Find<BSTTuple<TESBoundObject *, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int>, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator> const &, TESBoundObject *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int> const &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ComponentFinder>(ComponentFinder &) const;
template void BGSInventoryList::ForEach<ComponentFinder>(ComponentFinder &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSArtObject *>(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSConstructibleObject const *const &, BGSArtObject *&) const;
template bool TESFile::GetChunkDataStruct<BGSConstructibleObject::ConstructibleObjectData>(BGSConstructibleObject::ConstructibleObjectData &);
template bool TESFile::GetChunkFormID<BGSArtObject>(BGSArtObject *&);
template bool TESForm::InitItemT<BGSKeyword>(BGSKeyword *&, unsigned int &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSConstructibleObject const *const &, BGSArtObject *const &)>(void (&)(BGSConstructibleObject const *const &, BGSArtObject *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSConstructibleObject const *const &, BGSArtObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSConstructibleObject const *const &, BGSArtObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BGSTypedKeywordValue<9>::BGSTypedKeywordValue();
template BGSTypedKeywordValueArray<9>::BGSTypedKeywordValueArray();
template BSScrapArray<CALCED_OBJECT>::BSScrapArray();
template BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<CALCED_OBJECT>::BSTArrayConstIterator(CALCED_OBJECT const *);
template BSTArrayIterator<CALCED_OBJECT>::BSTArrayIterator(CALCED_OBJECT *);
template BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>::BSTDefaultScatterTable();
template BSTHashMap<BGSConstructibleObject const *, BGSArtObject *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSConstructibleObject const *, BGSArtObject *, BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>>>::BSTHashMapBase();
template BSTScatterTable<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSConstructibleObject const *, BGSArtObject *>::BSTScatterTableDefaultKVStorage(BGSConstructibleObject const *const &, BGSArtObject *const &);
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, BGSConstructibleObject const *const &, BGSArtObject *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template ConcreteFormFactory<BGSConstructibleObject, 143>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::ConcreteObjectFormFactory(char const *);
template TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int>::FirstObjectComparisonFunctor();
template BGSTypedKeywordValueArray<9>::~BGSTypedKeywordValueArray();
template BSTArrayConstIterator<CALCED_OBJECT>::~BSTArrayConstIterator();
template BSTArrayIterator<CALCED_OBJECT>::~BSTArrayIterator();
template BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>::~BSTDefaultScatterTable();
template BSTHashMap<BGSConstructibleObject const *, BGSArtObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSConstructibleObject const *, BGSArtObject *, BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>>>::~BSTHashMapBase();
template BSTScatterTable<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::~ConcreteObjectFormFactory();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSArtObject *const &);
template bool BSTArrayConstIterator<CALCED_OBJECT>::operator!=(BSTArrayConstIterator<CALCED_OBJECT> const &) const;
template BSTTuple<TESBoundObject *, unsigned int> const & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CALCED_OBJECT & BSTArrayIterator<CALCED_OBJECT>::operator*() const;
template BSTArrayIterator<CALCED_OBJECT> & BSTArrayIterator<CALCED_OBJECT>::operator++();
template bool TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int>::operator()(BSTTuple<TESBoundObject *, unsigned int> const &, TESBoundObject *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSConstructibleObject const *const &, BGSArtObject *const &) const;
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BGSTypedKeywordValue<9>::Clear();
template void BGSTypedKeywordValueArray<9>::Clear();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, BGSConstructibleObject const *const &, BGSArtObject *const &);
template TESForm * ConcreteFormFactory<BGSConstructibleObject, 143>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *);
template BSTTuple<TESBoundObject *, unsigned int> const & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSConstructibleObject const *, BGSArtObject *, BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>>>::GetAt(BGSConstructibleObject const *const &, BGSArtObject *&) const;
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSConstructibleObject const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSConstructibleObject const *const &, BGSArtObject *&) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSConstructibleObject, 143>::GetFormID() const;
template char const * ConcreteFormFactory<BGSConstructibleObject, 143>::GetFormName() const;
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::GetObjectType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::Hash(BGSConstructibleObject const *const &) const;
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BGSTypedKeywordValue<9>::Load(unsigned int, TESForm *);
template void BGSTypedKeywordValueArray<9>::LoadData(TESFile *, TESForm *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSConstructibleObject const *const &, BGSArtObject *const &);
template BGSConstructibleObject const *const & BSTScatterTableDefaultKVStorage<BGSConstructibleObject const *, BGSArtObject *>::QKey() const;
template BGSConstructibleObject const *const & BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSArtObject *const & BSTScatterTableDefaultKVStorage<BGSConstructibleObject const *, BGSArtObject *>::QValue() const;
template BGSArtObject *const & BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BGSConstructibleObject const *, BGSArtObject *, BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>>>::Remove(BGSConstructibleObject const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSConstructibleObject const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSConstructibleObject const *const &);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::SetAt(unsigned int, BSTTuple<TESBoundObject *, unsigned int> const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSConstructibleObject const *, BGSArtObject *, BSTDefaultScatterTable<BGSConstructibleObject const *, BGSArtObject *>>>::SetAt(BGSConstructibleObject const *const &, BGSArtObject *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSConstructibleObject const *const &, BGSArtObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSConstructibleObject const *, BGSArtObject *>::SetValue(BGSArtObject *const &);
template void BSTScatterTableEntry<BGSConstructibleObject const *, BGSArtObject *, ::BSTScatterTableDefaultKVStorage>::SetValue(BGSArtObject *const &);
template BSTArrayIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::end();
