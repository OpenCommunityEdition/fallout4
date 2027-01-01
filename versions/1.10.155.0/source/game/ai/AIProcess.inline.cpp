// The inline functions and templates of headers that the original's compiler wrote out for AIProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSVisitProceduresProcess;
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) TESCustomPackageData;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) GuardActorPackageData;
class __declspec(dllexport) Calendar;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess.local.h"
#include "game/ai/custompackages/guardpackage.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template unsigned int ArrayPartitionRecursive<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *), unsigned int, unsigned int);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::ConstructItems<EquippedItem const &>(unsigned int, unsigned int, EquippedItem const &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &) const;
template void BGSInventoryList::ForEach<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BuildMultiTargetObjectListFunctor>(BuildMultiTargetObjectListFunctor &) const;
template void BGSInventoryList::ForEach<BuildMultiTargetObjectListFunctor>(BuildMultiTargetObjectListFunctor &) const;
template void QuickSort<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *));
template unsigned int SortedInsert<EquippedItem, BSTArrayHeapAllocator>(BSTArray<EquippedItem, BSTArrayHeapAllocator> &, EquippedItem const &);
template BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<EquippedItemData>::NiPointer(EquippedItemData *);
template NiPointer<EquippedItemData> & NiPointer<EquippedItemData>::operator=(EquippedItemData *);
template TESPackage *& BSTArray<TESPackage *, BSScrapArrayAllocator>::operator[](unsigned int);
template EquippedItem & BSTArray<EquippedItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template EquippedItem const & BSTArray<EquippedItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template EquippedItem const & BSTArray<EquippedItem, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::Insert(unsigned int, EquippedItem const &);
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSTArrayHeapAllocator>::end();
