// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageDataObjectList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPackageDataObjectList;
class __declspec(dllexport) ObjectListItem;
class __declspec(dllexport) AIWorldLocationContext;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include "shared/ai/bgspackagedataobjectlist.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template bool CompareArrays<ObjectListItem, ArrayEqualFunctor<ObjectListItem, ObjectListItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &, BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<ObjectListItem, ObjectListItem> const &);
template bool CompareArrays<ObjectListItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &, BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &);
template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::ConstructItems<ObjectListItem const &>(unsigned int, unsigned int, ObjectListItem const &);
template unsigned int FindFirstGreaterEqualSorted<ObjectListItem, ArrayQuickSortFunctor<ObjectListItem>, BSTArrayHeapAllocator, ObjectListItem>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &, ObjectListItem const &, ArrayQuickSortFunctor<ObjectListItem> const &);
template bool TESFile::GetChunkDataStruct<BGSPackageDataObjectList::OBJECT_LIST_RADIUS_DATA>(BGSPackageDataObjectList::OBJECT_LIST_RADIUS_DATA &);
template unsigned int SortedInsert<ObjectListItem, ArrayQuickSortFunctor<ObjectListItem>, BSTArrayHeapAllocator>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> &, ObjectListItem const &, ArrayQuickSortFunctor<ObjectListItem> const &);
template AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<ObjectListItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<ObjectListItem>::BSTArrayConstIterator(ObjectListItem const *);
template BSTArrayConstIterator<ObjectListItem>::BSTArrayConstIterator(BSTArrayConstIterator<ObjectListItem> const &);
template BSTArrayIterator<ObjectListItem>::BSTArrayIterator(ObjectListItem *);
template BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>::BSTDerivedCreator();
template AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template BSTArray<ObjectListItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>::~BSTDerivedCreator();
template ObjectListItem & BSTArray<ObjectListItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template ObjectListItem const & BSTArray<ObjectListItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ObjectListItem const & BSTArrayConstIterator<ObjectListItem>::operator*() const;
template BSTArrayConstIterator<ObjectListItem> & BSTArrayConstIterator<ObjectListItem>::operator++();
template bool ArrayEqualFunctor<ObjectListItem, ObjectListItem>::operator()(ObjectListItem const &, ObjectListItem const &) const;
template unsigned int BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Add(ObjectListItem const &);
template unsigned int BSTArray<ObjectListItem, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Clear(bool);
template IPackageData * BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>::Create() const;
template void BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>::Destroy(IPackageData const *) const;
template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ObjectListItem const & BSTArray<ObjectListItem, BSTArrayHeapAllocator>::GetFirst() const;
template bool BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Insert(unsigned int, ObjectListItem const &);
template bool BSTArray<ObjectListItem, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<ObjectListItem, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<ObjectListItem, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<ObjectListItem, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<ObjectListItem> BSTArray<ObjectListItem, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<ObjectListItem> BSTArray<ObjectListItem, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<ObjectListItem> BSTArray<ObjectListItem, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<ObjectListItem> BSTArray<ObjectListItem, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int Find<ObjectListItem, ObjectListValidTargetFunctor, BSTArrayHeapAllocator, TESObjectREFR>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &, TESObjectREFR const &, unsigned int, ObjectListValidTargetFunctor const &);
template bool IsInArray<ObjectListItem, ObjectListValidTargetFunctor, BSTArrayHeapAllocator, TESObjectREFR>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> const &, TESObjectREFR const &, ObjectListValidTargetFunctor const &);
template unsigned int SortedInsert<ObjectListItem, BSTArrayHeapAllocator>(BSTArray<ObjectListItem, BSTArrayHeapAllocator> &, ObjectListItem const &);
#endif
