// The inline functions and templates of headers that the original's compiler wrote out for CombatInventory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatEquippedItem;
class __declspec(dllexport) CombatInventoryItemResource;
class __declspec(dllexport) CombatInventoryItemSlot;
class __declspec(dllexport) CombatEquipment;
class __declspec(dllexport) CombatInventoryItemDataMap;
class __declspec(dllexport) CombatInventoryItem;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) CombatInventoryItemComposite;
class __declspec(dllexport) CombatMagicItemData;
class __declspec(dllexport) CombatInventoryItemMagic;
#ifdef BETAVERSION
class __declspec(dllexport) CombatDebugText;
#endif

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatinventory.local.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BGSObjectInstance::operator!=<TESForm>(TESForm *) const;
template unsigned int BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::Add<CombatInventoryItem *>(CombatInventoryItem *);
template unsigned int BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::Add<CombatInventoryItem *>(CombatInventoryItem *);
template unsigned int ArrayPartitionRecursive<NiPointer<CombatInventoryItem>, int (*)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), BSTArrayHeapAllocator>(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> &, int (*const &)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<NiPointer<CombatInventoryItem>, int (*)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), BSTArrayHeapAllocator>(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> &, int (*const &)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), unsigned int, unsigned int);
template unsigned int BSCRC32::CRC<BGSObjectInstance>(BGSObjectInstance const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSObjectInstance, BSIntToType<16>>(BGSObjectInstance const &, unsigned int, BSIntToType<16>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, unsigned int, BGSObjectInstance const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::ConstructItems<CombatInventoryItem *const &>(unsigned int, unsigned int, CombatInventoryItem *const &);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::ConstructItems<BSTTuple<float, CombatInventoryItem *> const &>(unsigned int, unsigned int, BSTTuple<float, CombatInventoryItem *> const &);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, CombatInventoryItem *> const &>(unsigned int, unsigned int, BSTTuple<float, CombatInventoryItem *> const &);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<CombatInventoryItem> const &>(unsigned int, unsigned int, NiPointer<CombatInventoryItem> const &);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::ConstructItems<CombatInventoryItem *>(unsigned int, unsigned int, CombatInventoryItem *);
template void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::ConstructItems<CombatInventoryItem *>(unsigned int, unsigned int, CombatInventoryItem *);
template unsigned int Find<TESForm *, ArrayEqualFunctor<TESForm *, BGSObjectInstance>, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, BGSObjectInstance const &, unsigned int, ArrayEqualFunctor<TESForm *, BGSObjectInstance> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, CombatInventoryItem *>, int (*)(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &), BSScrapArrayAllocator, BSTTuple<float, CombatInventoryItem *>>(BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator> const &, BSTTuple<float, CombatInventoryItem *> const &, int (*const &)(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &));
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, CombatInventoryItem *>, int (*)(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &), BSScrapArrayAllocator, BSTTuple<float, CombatInventoryItem *>>(BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator> const &, BSTTuple<float, CombatInventoryItem *> const &, int (*const &)(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &), bool &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, CombatInventoryItem *>, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>, BSTTuple<float, CombatInventoryItem *>>(BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>> const &, BSTTuple<float, CombatInventoryItem *> const &, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, CombatInventoryItem *>, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>, BSTTuple<float, CombatInventoryItem *>>(BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>> const &, BSTTuple<float, CombatInventoryItem *> const &, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *> const &, bool &);
template unsigned int FindFirstGreaterEqualSorted<NiPointer<CombatInventoryItem>, int (*)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), BSTArrayHeapAllocator, NiPointer<CombatInventoryItem>>(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> const &, NiPointer<CombatInventoryItem> const &, int (*const &)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &));
template unsigned int FindFirstGreaterEqualSorted<NiPointer<CombatInventoryItem>, int (*)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), BSTArrayHeapAllocator, NiPointer<CombatInventoryItem>>(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> const &, NiPointer<CombatInventoryItem> const &, int (*const &)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), bool &);
template void BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSObjectInstance const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<BGSObjectInstance>(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> const *, unsigned int, BGSObjectInstance const &, BGSObjectInstance &) const;
template bool IsInArray<TESForm *, ArrayEqualFunctor<TESForm *, BGSObjectInstance>, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, BGSObjectInstance const &, ArrayEqualFunctor<TESForm *, BGSObjectInstance> const &);
template bool IsInArray<TESForm *, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, BGSObjectInstance const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (BGSObjectInstance const &, BGSObjectInstance const &)>(void (&)(BGSObjectInstance const &, BGSObjectInstance const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSObjectInstance const &, unsigned int const &)>(void (&)(BGSObjectInstance const &, unsigned int const &), bool);
template void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load<CombatInventoryItem>(BGSLoadFormBuffer *, NiPointer<CombatInventoryItem> &);
template void QuickSort<NiPointer<CombatInventoryItem>, int (*)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), BSTArrayHeapAllocator>(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> &, int (*const &)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &));
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSObjectInstance const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, unsigned int, BGSObjectInstance const &, BGSObjectInstance const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSObjectInstance const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BGSObjectInstance const &, BGSObjectInstance const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<float, CombatInventoryItem *>, int (*)(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &), BSScrapArrayAllocator>(BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator> &, BSTTuple<float, CombatInventoryItem *> const &, int (*const &)(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &));
template unsigned int SortedInsert<BSTTuple<float, CombatInventoryItem *>, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>(BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>> &, BSTTuple<float, CombatInventoryItem *> const &, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *> const &);
template unsigned int SortedInsert<NiPointer<CombatInventoryItem>, int (*)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &), BSTArrayHeapAllocator>(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> &, NiPointer<CombatInventoryItem> const &, int (*const &)(NiPointer<CombatInventoryItem> const &, NiPointer<CombatInventoryItem> const &));
template BSScrapArray<CombatInventoryItem *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, CombatInventoryItem *>>::BSScrapArray();
template BSScrapArray<CombatInventoryResourceManager::ActorValueEntry>::BSScrapArray();
template BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::BSTArray();
template BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::BSTArray();
template BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<2048> *);
template BSTArrayConstIterator<NiPointer<CombatInventoryItem>>::BSTArrayConstIterator(NiPointer<CombatInventoryItem> const *);
template BSTArrayConstIterator<NiPointer<CombatInventoryItem>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<CombatInventoryItem>> const &);
template BSTArrayConstIterator<BGSObjectInstance>::BSTArrayConstIterator(BSTArrayConstIterator<BGSObjectInstance> const &);
template BSTArrayIterator<NiPointer<CombatInventoryItem>>::BSTArrayIterator(NiPointer<CombatInventoryItem> *);
template BSTArrayIterator<NiPointer<CombatInventoryItem>>::BSTArrayIterator(BSTArrayIterator<NiPointer<CombatInventoryItem>> const &);
template BSTArrayIterator<BGSObjectInstance>::BSTArrayIterator(BSTArrayIterator<BGSObjectInstance> const &);
template BSTDefaultScatterTable<BGSObjectInstance, unsigned int>::BSTDefaultScatterTable(unsigned int);
template BSTDefaultScatterTable<BGSObjectInstance, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<BGSObjectInstance, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap(BSTHashMap<BGSObjectInstance, unsigned int, ::BSTDefaultScatterTable> const &);
template BSTHashMap<BGSObjectInstance, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::BSTHashMapBase(BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>> const &);
template BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSObjectInstance>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSObjectInstance, unsigned int>::BSTScatterTableDefaultKVStorage(BGSObjectInstance const &, unsigned int const &);
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSObjectInstance const &, unsigned int const &);
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, BGSObjectInstance const &, BGSObjectInstance const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<BGSObjectInstance, BGSObjectInstance>::BSTSetKeyValuePolicy(BGSObjectInstance const &, BGSObjectInstance const &);
template BSTSmallArray<BSTTuple<float, CombatInventoryItem *>, 128>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<2048>::BSTSmallArrayHeapAllocator();
template BSTTuple<float, CombatInventoryItem *>::BSTTuple(float const &, CombatInventoryItem *const &);
template BSTTuple<float, CombatInventoryItem *>::BSTTuple(BSTTuple<float, CombatInventoryItem *> const &);
template BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>> *);
template TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *>::FirstObjectSortingFunctor();
template NiPointer<CombatInventoryItem>::NiPointer(NiPointer<CombatInventoryItem> const &);
template NiPointer<CombatInventoryItem>::NiPointer(CombatInventoryItem *);
template NiPointer<CombatInventoryItem>::NiPointer();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::~BSTArray();
template BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<NiPointer<CombatInventoryItem>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<CombatInventoryItem>>::~BSTArrayIterator();
template BSTDefaultScatterTable<BGSObjectInstance, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<BGSObjectInstance, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSObjectInstance>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSObjectInstance, unsigned int>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<BGSObjectInstance, BGSObjectInstance>::~BSTSetKeyValuePolicy();
template NiPointer<CombatInventoryItem>::~NiPointer();
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTArrayIterator<NiPointer<CombatInventoryItem>> const & BSTArrayIterator<NiPointer<CombatInventoryItem>>::operator=(BSTArrayIterator<NiPointer<CombatInventoryItem>> const &);
template BSTArrayIterator<BGSObjectInstance> const & BSTArrayIterator<BGSObjectInstance>::operator=(BSTArrayIterator<BGSObjectInstance> const &);
template NiPointer<CombatInventoryItem> & NiPointer<CombatInventoryItem>::operator=(CombatInventoryItem *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSObjectInstance const &);
template bool NiPointer<CombatInventoryItem>::operator==(CombatInventoryItem *) const;
template bool BSTArrayConstIterator<NiPointer<CombatInventoryItem>>::operator!=(BSTArrayConstIterator<NiPointer<CombatInventoryItem>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template CombatInventoryItem *& BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, CombatInventoryItem *> & BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::operator[](unsigned int);
template BSTTuple<float, CombatInventoryItem *> const & BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::operator[](unsigned int) const;
template BSTTuple<float, CombatInventoryItem *> const & BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CombatInventoryResourceManager::ActorValueEntry & BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::operator[](unsigned int);
template CombatInventoryResourceManager::ActorValueEntry const & BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::operator[](unsigned int) const;
template NiPointer<CombatInventoryItem> & BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<CombatInventoryItem> const & BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatEquippedItem & BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatEquippedItem const & BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatInventoryItem * NiPointer<CombatInventoryItem>::operator->() const;
template NiPointer<CombatInventoryItem> const & BSTArrayConstIterator<NiPointer<CombatInventoryItem>>::operator*() const;
template NiPointer<CombatInventoryItem> & BSTArrayIterator<NiPointer<CombatInventoryItem>>::operator*() const;
template BSTArrayConstIterator<NiPointer<CombatInventoryItem>> & BSTArrayConstIterator<NiPointer<CombatInventoryItem>>::operator++();
template BSTArrayIterator<NiPointer<CombatInventoryItem>> & BSTArrayIterator<NiPointer<CombatInventoryItem>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<TESForm *, BGSObjectInstance>::operator()(TESForm *const &, BGSObjectInstance const &) const;
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::operator()(BGSObjectInstance const &, unsigned int const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem *>::operator()(BSTTuple<float, CombatInventoryItem *> const &, BSTTuple<float, CombatInventoryItem *> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(BGSObjectInstance const &, BGSObjectInstance const &) const;
template CombatInventoryItem * NiPointer<CombatInventoryItem>::Acquire(CombatInventoryItem *);
template unsigned int BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::Add(CombatInventoryItem *const &);
template bool BSTSetBase<BSTSetTraits<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(BGSObjectInstance const &);
template unsigned int BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<2048>::Allocate(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::Clear(bool);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSObjectInstance const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, BGSObjectInstance const &, BGSObjectInstance const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *) const;
template void BSTSmallArrayHeapAllocator<2048>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *);
template void BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template EquipSlotData const & BSTArray<EquipSlotData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<CombatInventoryItem> const & BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::GetAt(BGSObjectInstance const &, unsigned int &) const;
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSObjectInstance const &) const;
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> const *, unsigned int, BGSObjectInstance const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSObjectInstance const &, unsigned int &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(BGSObjectInstance const &, BGSObjectInstance &) const;
template unsigned int BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<CombatInventoryItem>>);
template unsigned int BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSObjectInstance>);
template bool BSTSetBase<BSTSetTraits<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(BGSObjectInstance const &) const;
template BSTTuple<float, CombatInventoryItem *> & BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSObjectInstance>::Hash(BGSObjectInstance const &) const;
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<CombatInventoryItem *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *);
template bool BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::Insert(unsigned int, BSTTuple<float, CombatInventoryItem *> const &);
template bool BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, CombatInventoryItem *> const &);
template bool BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::Insert(unsigned int, NiPointer<CombatInventoryItem> const &);
template bool BSTArray<BSTTuple<float, CombatInventoryItem *>, BSTSmallArrayHeapAllocator<2048>>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSObjectInstance const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(BGSObjectInstance const &, BGSObjectInstance const &);
template unsigned int BSTSmallArrayHeapAllocator<2048>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<2048>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<2048>::QBuffer() const;
template struct Emit<const BSTArray<EquipSlotData, BSTArrayHeapAllocator> & (TESRace::*)() const, &TESRace::QEquipSlotArray>;
template struct Emit<const NiPointer<CombatInventoryItem> & (CombatEquippedItem::*)() const, &CombatEquippedItem::QItem>;
template BGSObjectInstance const & BSTScatterTableDefaultKVStorage<BGSObjectInstance, unsigned int>::QKey() const;
template BGSObjectInstance const & BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSObjectInstance const & BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>::QKey() const;
template BGSObjectInstance const & BSTSetKeyValuePolicy<BGSObjectInstance, BGSObjectInstance>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::QSize() const;
template unsigned int BSTSetBase<BSTSetTraits<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BGSObjectInstance, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSObjectInstance const & BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>::QValue() const;
template BGSObjectInstance const & BSTSetKeyValuePolicy<BGSObjectInstance, BGSObjectInstance>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<2048>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void NiPointer<CombatInventoryItem>::Release(CombatInventoryItem *);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, unsigned int, BGSObjectInstance const &);
template BSTArrayIterator<NiPointer<CombatInventoryItem>> BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<CombatInventoryItem>>);
template BSTArrayIterator<BGSObjectInstance> BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSObjectInstance>);
template bool BSTSetBase<BSTSetTraits<BGSObjectInstance, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(BGSObjectInstance const &);
template BSTArrayIterator<NiPointer<CombatInventoryItem>> BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<CombatInventoryItem>>);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(BGSObjectInstance const &);
template void BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::RemoveLast();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance, unsigned int, BSTDefaultScatterTable<BGSObjectInstance, unsigned int>>>::SetAt(BGSObjectInstance const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSObjectInstance const &, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(BGSObjectInstance const &, BGSObjectInstance const &);
template bool BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSObjectInstance, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, ::BSTSetKeyValuePolicy>::SetValue(BGSObjectInstance const &);
template void BSTSetKeyValuePolicy<BGSObjectInstance, BGSObjectInstance>::SetValue(BGSObjectInstance const &);
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<NiPointer<CombatInventoryItem>, 8>::Swap(NiPointer<CombatInventoryItem> *, NiPointer<CombatInventoryItem> *);
template BSTArrayIterator<NiPointer<CombatInventoryItem>> BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<CombatInventoryItem>> BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSObjectInstance> BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<CombatInventoryItem>> BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<CombatInventoryItem>> BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSObjectInstance> BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool IsInArray<CombatEquippedItem, FindEquippedItemFunctor2, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> const &, BGSObjectInstance const &, FindEquippedItemFunctor2 const &);
template bool IsInArray<CombatEquippedItem, FindEquippedItemFunctor, BSTArrayHeapAllocator, CombatInventoryItem *>(BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> const &, CombatInventoryItem *const &, FindEquippedItemFunctor const &);
template BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSObjectInstance>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSObjectInstance, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) CombatInventoryItemSlot::Slots(); }
#pragma inline_depth()
