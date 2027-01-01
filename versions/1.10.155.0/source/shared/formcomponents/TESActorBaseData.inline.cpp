// The inline functions and templates of headers that the original's compiler wrote out for TESActorBaseData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESFaction;
class __declspec(dllexport) TESForm;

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
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/teslevcharacter.h"
#include "shared/tesforms/objects/teslevitem.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<TESLevCharacter *>(TESLevCharacter *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESLevCharacter *>(TESLevCharacter *const &, unsigned int, BSIntToType<8>);
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<TESFaction *const &>(unsigned int, unsigned int, TESFaction *const &);
template void TESForm::CopyMember<TESGlobal>(TESGlobal *, TESGlobal *&, TESForm *);
template unsigned int Find<TESFaction *, ArrayEqualFunctor<TESFaction *, TESFaction *>, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &, unsigned int, ArrayEqualFunctor<TESFaction *, TESFaction *> const &);
template unsigned int Find<TESFaction *, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESForm *>(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESLevCharacter *const &, TESForm *&) const;
template bool TESForm::InitItemT<TESGlobal>(TESGlobal *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESGlobal, TESForm::DefaultFormIDResolver<TESGlobal>>(TESGlobal *&, unsigned int &, TESForm *);
template bool IsInArray<TESFaction *, ArrayEqualFunctor<TESFaction *, TESFaction *>, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &, ArrayEqualFunctor<TESFaction *, TESFaction *> const &);
template bool IsInArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESLevCharacter *const &, TESForm *const &)>(void (&)(TESLevCharacter *const &, TESForm *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESLevCharacter *const &, TESForm *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESLevCharacter *const &, TESForm *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSScrapArray<CALCED_OBJECT>::BSScrapArray(unsigned int);
template BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<1024> *);
template BSTDefaultScrapScatterTable<TESLevCharacter *, TESForm *>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *, TESForm *, BSTDefaultScrapScatterTable<TESLevCharacter *, TESForm *>>>::BSTHashMapBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableDefaultHashPolicy<TESLevCharacter *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESLevCharacter *, TESForm *>::BSTScatterTableDefaultKVStorage(TESLevCharacter *const &, TESForm *const &);
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *, TESLevCharacter *const &, TESForm *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<TESLevCharacter *, TESForm *>::BSTScrapHashMap(unsigned int);
template NiTMap<TESForm *, bool>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::NiTMapBase(unsigned int);
template BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::~BSTArrayAllocatorFunctor();
template BSTDefaultScrapScatterTable<TESLevCharacter *, TESForm *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *, TESForm *, BSTDefaultScrapScatterTable<TESLevCharacter *, TESForm *>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESLevCharacter *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<TESLevCharacter *, TESForm *>::~BSTScrapHashMap();
template NiTMap<TESForm *, bool>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::~NiTMapBase();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(TESForm *const &);
template TESFaction *const & BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int) const;
template CALCED_OBJECT & BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<TESFaction *, TESFaction *>::operator()(TESFaction *const &, TESFaction *const &) const;
template TESGlobal * TESForm::DefaultFormIDResolver<TESGlobal>::operator()(unsigned int &);
template unsigned int BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::Add(TESFaction *const &);
template unsigned int BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1024>::Allocate(unsigned int, unsigned int);
template void * DFALL<NiTMapItem<TESForm *, bool>>::Allocate();
template void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::Clear(bool);
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::ClearValue(NiTMapItem<TESForm *, bool> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *, TESLevCharacter *const &, TESForm *const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Deallocate() const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<1024>::Deallocate();
template void DFALL<NiTMapItem<TESForm *, bool>>::Deallocate(void *);
template void NiTMap<TESForm *, bool>::DeleteItem(NiTMapItem<TESForm *, bool> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *, TESForm *, BSTDefaultScrapScatterTable<TESLevCharacter *, TESForm *>>>::GetAt(TESLevCharacter *const &, TESForm *&) const;
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESLevCharacter *const &) const;
template bool NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::GetAt(TESForm *, bool &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESLevCharacter *const &, TESForm *&) const;
template struct Emit<unsigned short (TESActorBaseData::*)(), &TESActorBaseData::GetBaseDisposition>;
template struct Emit<unsigned short (TESActorBaseData::*)() const, &TESActorBaseData::GetCalcLevelMax>;
template struct Emit<unsigned short (TESActorBaseData::*)() const, &TESActorBaseData::GetCalcLevelMin>;
template struct Emit<TESLevItem * (TESActorBaseData::*)(), &TESActorBaseData::GetDeathItem>;
template struct Emit<int * (TESActorBaseData::*)(), &TESActorBaseData::GetFlags>;
template struct Emit<unsigned short (TESActorBaseData::*)() const, &TESActorBaseData::GetLevelExact>;
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<BGSVoiceType * (TESActorBaseData::*)() const, &TESActorBaseData::GetVoiceType>;
template unsigned int BSTScatterTableDefaultHashPolicy<TESLevCharacter *>::Hash(TESLevCharacter *const &) const;
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template bool NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::IsKeysEqual(TESForm *, TESForm *) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::KeyToHashIndex(TESForm *) const;
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<TESForm *, bool> * NiTMap<TESForm *, bool>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESLevCharacter *const &, TESForm *const &);
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<1024>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<1024>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<1024>::QBuffer() const;
template struct Emit<bool (TESActorBaseData::*)() const, &TESActorBaseData::QCalcForAllTemplates>;
template TESLevCharacter *const & BSTScatterTableDefaultKVStorage<TESLevCharacter *, TESForm *>::QKey() const;
template TESLevCharacter *const & BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template TESForm *const & BSTScatterTableDefaultKVStorage<TESLevCharacter *, TESForm *>::QValue() const;
template TESForm *const & BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<short (TESActorBaseData::*)() const, &TESActorBaseData::QXPValueOffset>;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1024>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::RemoveAll();
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::RemoveFast(unsigned int, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *, TESForm *, BSTDefaultScrapScatterTable<TESLevCharacter *, TESForm *>>>::SetAt(TESLevCharacter *const &, TESForm *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::SetAt(TESForm *, bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESLevCharacter *const &, TESForm *const &);
template struct Emit<void (TESActorBaseData::*)(TESLevItem *), &TESActorBaseData::SetDeathItem>;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESLevCharacter *, TESForm *>::SetValue(TESForm *const &);
template void BSTScatterTableEntry<TESLevCharacter *, TESForm *, ::BSTScatterTableDefaultKVStorage>::SetValue(TESForm *const &);
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::SetValue(NiTMapItem<TESForm *, bool> *, TESForm *, bool);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(TESActorBaseData *p, TESActorBase ** a0) { p->TESActorBaseData::CopyFromTemplateForms(a0); }
void EmitCall2(const TESActorBaseData *p) { p->TESActorBaseData::GetInvulnerable(); }
void EmitCall3(const TESActorBaseData *p) { p->TESActorBaseData::GetIsGhost(); }
#pragma inline_depth()
