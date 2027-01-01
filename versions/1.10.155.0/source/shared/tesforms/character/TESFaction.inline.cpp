// The inline functions and templates of headers that the original's compiler wrote out for TESFaction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) TESFaction;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aitimer.h"
#include "shared/ai/packagelocation.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesreactionform.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesfaction.local.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<TESNPC const *>(TESNPC const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESNPC const *>(TESNPC const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESNPC const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void TESReactionForm::ForEachReaction<ReactionsFunctor>(ReactionsFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESNPC const *const &, unsigned int &) const;
template bool TESFile::GetChunkDataStruct<FACTION_CRIME_DATA_VALUES>(FACTION_CRIME_DATA_VALUES &);
template bool TESFile::GetChunkDataStruct<FACTION_VENDOR_DATA_VALUES>(FACTION_VENDOR_DATA_VALUES &);
template bool TESFile::GetChunkDataStruct<PACK_LOC_FILE>(PACK_LOC_FILE &);
template bool TESFile::GetChunkDataStructStream<GROUP_REACTION>(GROUP_REACTION &);
template bool TESForm::InitItemT<BGSOutfit>(BGSOutfit *&, unsigned int &);
template bool TESForm::InitItemT<BGSOutfit>(BGSOutfit *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESObjectREFR>(TESObjectREFR *&, unsigned int &);
template bool TESForm::InitItemTT<BGSOutfit, TESForm::DefaultFormIDResolver<BGSOutfit>>(BGSOutfit *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESNPC const *const &, unsigned int const &)>(void (&)(TESNPC const *const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESNPC const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESNPC const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSSimpleList<RANK_DATA *>::BSSimpleList(RANK_DATA *const &);
template BSSimpleList<RANK_DATA *>::BSSimpleList();
template BSTDefaultScatterTable<TESNPC const *, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<TESNPC const *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESNPC const *, unsigned int, BSTDefaultScatterTable<TESNPC const *, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESNPC const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESNPC const *, unsigned int>::BSTScatterTableDefaultKVStorage(TESNPC const *const &, unsigned int const &);
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, TESNPC const *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template ConcreteFormFactory<TESFaction, 14>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<RANK_DATA *>::~BSSimpleList();
template BSTDefaultScatterTable<TESNPC const *, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<TESNPC const *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESNPC const *, unsigned int, BSTDefaultScatterTable<TESNPC const *, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESNPC const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::~ConcreteObjectFormFactory();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template BGSOutfit * TESForm::DefaultFormIDResolver<BGSOutfit>::operator()(unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESNPC const *const &, unsigned int const &) const;
template void BSSimpleList<RANK_DATA *>::AddHead(RANK_DATA *const &, BSSimpleList<RANK_DATA *> * (*)(RANK_DATA *, void *), void *);
template void BSSimpleList<RANK_DATA *>::AddTail(RANK_DATA *const &, BSSimpleList<RANK_DATA *> * (*)(RANK_DATA *, void *), void *);
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, TESNPC const *const &, unsigned int const &);
template TESForm * ConcreteFormFactory<TESFaction, 14>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<TESNPC const *, unsigned int, BSTDefaultScatterTable<TESNPC const *, unsigned int>>>::GetAt(TESNPC const *const &, unsigned int &) const;
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESNPC const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESNPC const *const &, unsigned int &) const;
template ENUM_FORM_ID ConcreteFormFactory<TESFaction, 14>::GetFormID() const;
template char const * ConcreteFormFactory<TESFaction, 14>::GetFormName() const;
template RANK_DATA *const & BSSimpleList<RANK_DATA *>::GetItem() const;
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<RANK_DATA *> * BSSimpleList<RANK_DATA *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::GetObjectType() const;
template struct Emit<BSSimpleList<RANK_DATA *> * (TESFaction::*)(), &TESFaction::GetRankDataList>;
template unsigned int BSTScatterTableDefaultHashPolicy<TESNPC const *>::Hash(TESNPC const *const &) const;
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSSimpleList<RANK_DATA *>::IsEmpty() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESNPC const *const &, unsigned int const &);
template TESNPC const *const & BSTScatterTableDefaultKVStorage<TESNPC const *, unsigned int>::QKey() const;
template TESNPC const *const & BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<TESNPC const *, unsigned int, BSTDefaultScatterTable<TESNPC const *, unsigned int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<TESNPC const *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<TESNPC const *, unsigned int, BSTDefaultScatterTable<TESNPC const *, unsigned int>>>::Remove(TESNPC const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESNPC const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESNPC const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESNPC const *, unsigned int, BSTDefaultScatterTable<TESNPC const *, unsigned int>>>::SetAt(TESNPC const *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESNPC const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESNPC const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESNPC const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<TESNPC const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
