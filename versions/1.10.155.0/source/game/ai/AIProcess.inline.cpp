// The inline functions and templates of headers that the original's compiler wrote out for AIProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSVisitProceduresProcess;
class __declspec(dllexport) EquippedItem;
struct __declspec(dllexport) EvaluateForAcquire_Results;
struct __declspec(dllexport) ObjectstoAcquire;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) TESCustomPackageData;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) GuardActorPackageData;
class __declspec(dllexport) Calendar;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/custompackages/guardpackage.h"
#include "game/ai/playercharacter.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int ArrayPartitionRecursive<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *), unsigned int, unsigned int);
template void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::ConstructItems<ObjectstoAcquire const &>(unsigned int, unsigned int, ObjectstoAcquire const &);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::ConstructItems<EquippedItem const &>(unsigned int, unsigned int, EquippedItem const &);
template unsigned int FindFirstGreaterEqualSorted<EquippedItem, ArrayQuickSortFunctor<EquippedItem>, BSTArrayHeapAllocator, EquippedItem>(BSTArray<EquippedItem, BSTArrayHeapAllocator> const &, EquippedItem const &, ArrayQuickSortFunctor<EquippedItem> const &);
template unsigned int FindFirstGreaterEqualSorted<EquippedItem, ArrayQuickSortFunctor<EquippedItem>, BSTArrayHeapAllocator, EquippedItem>(BSTArray<EquippedItem, BSTArrayHeapAllocator> const &, EquippedItem const &, ArrayQuickSortFunctor<EquippedItem> const &, bool &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &) const;
template void BGSInventoryList::ForEach<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BuildMultiTargetObjectListFunctor>(BuildMultiTargetObjectListFunctor &) const;
template void BGSInventoryList::ForEach<BuildMultiTargetObjectListFunctor>(BuildMultiTargetObjectListFunctor &) const;
template void BGSInventoryList::ForEach<EvaluateInventoryFunctor>(EvaluateInventoryFunctor &) const;
template void TESObjectREFR::ForEachInventoryItem<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &, bool) const;
template void TESObjectREFR::ForEachInventoryItem<BuildMultiTargetObjectListFunctor>(BuildMultiTargetObjectListFunctor &, bool) const;
template void TESObjectREFR::ForEachInventoryItem<EvaluateInventoryFunctor>(EvaluateInventoryFunctor &, bool) const;
template void QuickSort<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *));
template unsigned int SortedInsert<EquippedItem, ArrayQuickSortFunctor<EquippedItem>, BSTArrayHeapAllocator>(BSTArray<EquippedItem, BSTArrayHeapAllocator> &, EquippedItem const &, ArrayQuickSortFunctor<EquippedItem> const &);
template unsigned int SortedInsert<EquippedItem, BSTArrayHeapAllocator>(BSTArray<EquippedItem, BSTArrayHeapAllocator> &, EquippedItem const &);
template BSScrapArray<ObjectstoAcquire>::BSScrapArray();
template BSSimpleList<ObjectstoAcquire *>::BSSimpleList(ObjectstoAcquire *const &);
template BSSimpleList<ObjectstoAcquire *>::BSSimpleList();
template BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::BSTArray();
template BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<EquippedItemData>::NiPointer(EquippedItemData *);
template BSScrapArray<ObjectstoAcquire>::~BSScrapArray();
template BSSimpleList<ObjectstoAcquire *>::~BSSimpleList();
template BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::~BSTArray();
template NiPointer<EquippedItemData> & NiPointer<EquippedItemData>::operator=(EquippedItemData *);
template TESPackage *& BSTArray<TESPackage *, BSScrapArrayAllocator>::operator[](unsigned int);
template EquippedItem & BSTArray<EquippedItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template EquippedItem const & BSTArray<EquippedItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template int ArrayQuickSortFunctor<EquippedItem>::operator()(EquippedItem const &, EquippedItem const &) const;
template unsigned int BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::Add(ObjectstoAcquire const &);
template void BSSimpleList<ObjectstoAcquire *>::AddHead(ObjectstoAcquire *const &, BSSimpleList<ObjectstoAcquire *> * (*)(ObjectstoAcquire *, void *), void *);
template unsigned int BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template EquippedItem const & BSTArray<EquippedItem, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ObjectstoAcquire *const & BSSimpleList<ObjectstoAcquire *>::GetItem() const;
template BSSimpleList<ObjectstoAcquire *> * BSSimpleList<ObjectstoAcquire *>::GetNext() const;
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::Insert(unsigned int, EquippedItem const &);
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<ObjectstoAcquire *>::IsEmpty() const;
template unsigned int BSSimpleList<ObjectstoAcquire *>::ItemsInList() const;
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSSimpleList<ObjectstoAcquire *>::SetItem(ObjectstoAcquire *const &);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<TESPackage *, 8>::Swap(TESPackage **, TESPackage **);
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSTArrayHeapAllocator>::end();
