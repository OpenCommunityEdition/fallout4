// The inline functions and templates of headers that the original's compiler wrote out for ActorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipSlot;
class __declspec(dllexport) AIProcess;
namespace ActorUtils { class __declspec(dllexport) ArmorRatingVisitorBase; }
class __declspec(dllexport) ActorValue;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/misc/actorutils.h"
#include "game/misc/actorutils.local.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Add<ActorValueInfo const &, float>(ActorValueInfo const &, float);
template unsigned int BSCRC32::CRC<BGSDamageType const *>(BGSDamageType const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSDamageType const *>(BGSDamageType const *const &, unsigned int, BSIntToType<8>);
template void TESObjectARMO::InstanceData::ForEachDamageType<ResistanceCollection>(ResistanceCollection &) const;
template void TESObjectREFR::ForEachEquippedItem<DamageResistanceCollector>(DamageResistanceCollector &) const;
template void BGSTypedFormValuePair::ForEachPair<ResistanceCollection>(ResistanceCollection const &, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> const *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSDamageType const *const &, int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSDamageType const *const &, int const &)>(void (&)(BGSDamageType const *const &, int const &), bool);
template void ActorUtils::ModifyActorValueProperties<TESObjectARMO::InstanceData>(Actor &, TESObjectARMO::InstanceData const *, bool);
template void ActorUtils::ModifyActorValueProperties<TESObjectWEAP::InstanceData>(Actor &, TESObjectWEAP::InstanceData const *, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSDamageType const *const &, int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSDamageType const *const &, int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArrayConstIterator<BGSKeyword *>::BSTArrayConstIterator(BGSKeyword *const *);
template BSTArrayIterator<BGSKeyword *>::BSTArrayIterator(BGSKeyword **);
template BSTArrayIterator<EquippedItem>::BSTArrayIterator(EquippedItem *);
template BSTDefaultScrapScatterTable<BGSDamageType const *, int>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::BSTHashMapBase();
template BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::BSTScatterTableDefaultKVStorage(BGSDamageType const *const &, int const &);
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BGSDamageType const *const &, int const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSDamageType const *, int>::BSTScrapHashMap();
template BSTTuple<ActorValueInfo const &, float>::BSTTuple(ActorValueInfo const &, float const &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArrayConstIterator<BGSKeyword *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSKeyword *>::~BSTArrayIterator();
template BSTArrayIterator<EquippedItem>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<BGSDamageType const *, int>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::~BSTHashMapBase();
template BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSDamageType const *, int>::~BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(int const &);
template bool BSTArrayConstIterator<BGSKeyword *>::operator!=(BSTArrayConstIterator<BGSKeyword *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template EquippedItem & BSTArray<EquippedItem, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSKeyword *& BSTArrayIterator<BGSKeyword *>::operator*() const;
template EquippedItem & BSTArrayIterator<EquippedItem>::operator*() const;
template BSTArrayIterator<BGSKeyword *> & BSTArrayIterator<BGSKeyword *>::operator++();
template BSTArrayIterator<EquippedItem> & BSTArrayIterator<EquippedItem>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BGSDamageType const *const &, int const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template void BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BGSDamageType const *&, int &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::GetAt(BGSDamageType const *const &, int &) const;
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSDamageType const *const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BGSDamageType const *&, int &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSDamageType const *const &, int &) const;
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::Hash(BGSDamageType const *const &) const;
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<float (*)(float), &NiASin>;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSDamageType const *const &, int const &);
template char const * BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<ActorValueInfo const &, float> const * BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<EquippedItem, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BGSDamageType const *const & BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::QKey() const;
template BGSDamageType const *const & BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template int const & BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::QValue() const;
template int const & BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<EquippedItem, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::SetAt(BGSDamageType const *const &, int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSDamageType const *const &, int const &);
template bool BSTArray<EquippedItem, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::SetValue(int const &);
template void BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>::SetValue(int const &);
template BSTArrayIterator<BGSKeyword *> BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSKeyword *> BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::CopyTo<EquippedItem, BSScrapArrayAllocator>(BSTArray<EquippedItem, BSScrapArrayAllocator> &) const;
template void TESObjectARMO::InstanceData::ForEachDamageType<DamageResistanceCollector>(DamageResistanceCollector &) const;
template void TESObjectREFR::ForEachEquippedItem<ResistanceCollection>(ResistanceCollection &) const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template void BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
