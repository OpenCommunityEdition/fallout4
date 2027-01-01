// The inline functions and templates of headers that the original's compiler wrote out for TESIdleManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESConditionItem;
class __declspec(dllexport) ActionOutput;
class __declspec(dllexport) BGSAction;
class __declspec(dllexport) TESIdleForm;
struct __declspec(dllexport) CONDITION_ITEM_DATA;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstcaseinsensitivestringmap.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitstringmap.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesidlemanager.local.h"

template unsigned int AddUnique<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>(BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator> &, IDLE_ANIM_ROOT *const &);
template void AllocateSufficient<BSFixedString, BSScrapArrayAllocator>(BSTArray<BSFixedString, BSScrapArrayAllocator> &, unsigned int);
template void ClearArray<TESIdleForm, BSTArrayHeapAllocator>(BSTArray<TESIdleForm *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::ConstructItems<IDLE_ANIM_ROOT *const &>(unsigned int, unsigned int, IDLE_ANIM_ROOT *const &);
template void BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::ConstructItems<TESIdleForm *const &>(unsigned int, unsigned int, TESIdleForm *const &);
template unsigned int Find<IDLE_ANIM_ROOT *, ArrayEqualFunctor<IDLE_ANIM_ROOT *, IDLE_ANIM_ROOT *>, BSScrapArrayAllocator, IDLE_ANIM_ROOT *>(BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator> const &, IDLE_ANIM_ROOT *const &, unsigned int, ArrayEqualFunctor<IDLE_ANIM_ROOT *, IDLE_ANIM_ROOT *> const &);
template unsigned int Find<IDLE_ANIM_ROOT *, BSScrapArrayAllocator, IDLE_ANIM_ROOT *>(BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator> const &, IDLE_ANIM_ROOT *const &);
template unsigned int Find<TESIdleForm *, ArrayEqualFunctor<TESIdleForm *, TESIdleForm *>, BSTArrayHeapAllocator, TESIdleForm *>(BSTArray<TESIdleForm *, BSTArrayHeapAllocator> const &, TESIdleForm *const &, unsigned int, ArrayEqualFunctor<TESIdleForm *, TESIdleForm *> const &);
template BSContainer::ForEachResult BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<TESIdleForm>>(BSContainer::ArrayElementDeleter<TESIdleForm> &);
template bool TESCondition::IsTrue<ConditionItemIsTrueForActivateObjectCheck>(ConditionCheckParams &, ConditionItemIsTrueForActivateObjectCheck const &) const;
template bool RemoveFirstEqual<TESIdleForm *, ArrayEqualFunctor<TESIdleForm *, TESIdleForm *>, BSTArrayHeapAllocator, TESIdleForm *>(BSTArray<TESIdleForm *, BSTArrayHeapAllocator> &, TESIdleForm *const &, ArrayEqualFunctor<TESIdleForm *, TESIdleForm *> const &);
template bool RemoveFirstEqual<TESIdleForm *, BSTArrayHeapAllocator, TESIdleForm *>(BSTArray<TESIdleForm *, BSTArrayHeapAllocator> &, TESIdleForm *const &);
template BSContainer::ArrayElementDeleter<TESIdleForm>::ArrayElementDeleter();
template BSScrapArray<IDLE_ANIM_ROOT *>::BSScrapArray(unsigned int);
template BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<IDLE_ANIM_ROOT *>::BSTArrayConstIterator(IDLE_ANIM_ROOT *const *);
template BSTArrayConstIterator<TESIdleForm *>::BSTArrayConstIterator(TESIdleForm *const *);
template BSTArrayConstIterator<TESIdleForm *>::BSTArrayConstIterator(BSTArrayConstIterator<TESIdleForm *> const &);
template BSTArrayIterator<IDLE_ANIM_ROOT *>::BSTArrayIterator(IDLE_ANIM_ROOT **);
template BSTArrayIterator<TESIdleForm *>::BSTArrayIterator(TESIdleForm **);
template BSTArrayIterator<TESIdleForm *>::BSTArrayIterator(BSTArrayIterator<TESIdleForm *> const &);
template BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::BSTCaseInsensitiveStringMap(unsigned int, bool);
template BSTSingletonSDM<TESIdleManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<TESIdleManager>::BSTSingletonSDMOpStaticBuffer();
template NiTMap<char const *, IDLE_ANIM_ROOT *>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::NiTMapBase(unsigned int);
template NiTStringMap<IDLE_ANIM_ROOT *>::NiTStringMap(unsigned int, bool);
template NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::NiTStringTemplateMap(unsigned int, bool);
template BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<IDLE_ANIM_ROOT *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESIdleForm *>::~BSTArrayConstIterator();
template BSTArrayIterator<IDLE_ANIM_ROOT *>::~BSTArrayIterator();
template BSTArrayIterator<TESIdleForm *>::~BSTArrayIterator();
template BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::~BSTCaseInsensitiveStringMap();
template BSTSingletonSDM<TESIdleManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<TESIdleManager>::~BSTSingletonSDMOpStaticBuffer();
template NiTMap<char const *, IDLE_ANIM_ROOT *>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::~NiTMapBase();
template NiTStringMap<IDLE_ANIM_ROOT *>::~NiTStringMap();
template NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::~NiTStringTemplateMap();
template BSTArrayIterator<TESIdleForm *> const & BSTArrayIterator<TESIdleForm *>::operator=(BSTArrayIterator<TESIdleForm *> const &);
template bool BSTArrayConstIterator<IDLE_ANIM_ROOT *>::operator!=(BSTArrayConstIterator<IDLE_ANIM_ROOT *> const &) const;
template bool BSTArrayConstIterator<TESIdleForm *>::operator!=(BSTArrayConstIterator<TESIdleForm *> const &) const;
template IDLE_ANIM_ROOT *& BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::operator[](unsigned int);
template IDLE_ANIM_ROOT *const & BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESIdleForm *const & BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESIdleForm const *const & BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template IDLE_ANIM_ROOT *& BSTArrayIterator<IDLE_ANIM_ROOT *>::operator*() const;
template TESIdleForm *& BSTArrayIterator<TESIdleForm *>::operator*() const;
template BSTArrayIterator<IDLE_ANIM_ROOT *> & BSTArrayIterator<IDLE_ANIM_ROOT *>::operator++();
template BSTArrayIterator<TESIdleForm *> & BSTArrayIterator<TESIdleForm *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<TESIdleForm>::operator()(TESIdleForm *);
template bool ArrayEqualFunctor<IDLE_ANIM_ROOT *, IDLE_ANIM_ROOT *>::operator()(IDLE_ANIM_ROOT *const &, IDLE_ANIM_ROOT *const &) const;
template bool ArrayEqualFunctor<TESIdleForm *, TESIdleForm *>::operator()(TESIdleForm *const &, TESIdleForm *const &) const;
template unsigned int BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::Add(IDLE_ANIM_ROOT *const &);
template unsigned int BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::Add(TESIdleForm *const &);
template unsigned int BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::AddUninitialized();
template void * DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>::Allocate();
template void BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::Clear(bool);
template void NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::ClearValue(NiTMapItem<char const *, IDLE_ANIM_ROOT *> *);
template void NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::ClearValue(NiTMapItem<char const *, IDLE_ANIM_ROOT *> *);
template void DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>::Deallocate(void *);
template void NiTMap<char const *, IDLE_ANIM_ROOT *>::DeleteItem(NiTMapItem<char const *, IDLE_ANIM_ROOT *> *);
template void BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::GetAt(char const *, IDLE_ANIM_ROOT *&) const;
template void * NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::GetFirstPos() const;
template unsigned int BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESIdleForm *>);
template void NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::GetNext(void *&, char const *&, IDLE_ANIM_ROOT *&) const;
template unsigned int NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::HashChar(char, unsigned int) const;
template bool BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::IsKeysEqual(char const *, char const *) const;
template bool NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::IsKeysEqual(char const *, char const *) const;
template bool NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::IsKeysEqual(char const *, char const *) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::KeyToHashIndex(char const *) const;
template unsigned int NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::KeyToHashIndex(char const *) const;
template void BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<char const *, IDLE_ANIM_ROOT *> * NiTMap<char const *, IDLE_ANIM_ROOT *>::NewItem();
template void BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::RemoveAll();
template BSTArrayIterator<TESIdleForm *> BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESIdleForm *>);
template BSTArrayIterator<TESIdleForm *> BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<TESIdleForm *>);
template void BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::SetAt(char const *, IDLE_ANIM_ROOT *);
template void NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::SetGrowBy(unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<char const *, IDLE_ANIM_ROOT *>>, char const *, IDLE_ANIM_ROOT *>::SetValue(NiTMapItem<char const *, IDLE_ANIM_ROOT *> *, char const *, IDLE_ANIM_ROOT *);
template void NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT *>, IDLE_ANIM_ROOT *>::SetValue(NiTMapItem<char const *, IDLE_ANIM_ROOT *> *, char const *, IDLE_ANIM_ROOT *);
template BSTArrayIterator<IDLE_ANIM_ROOT *> BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESIdleForm *> BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<IDLE_ANIM_ROOT *> BSTArray<IDLE_ANIM_ROOT *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<TESIdleForm *> BSTArray<TESIdleForm *, BSTArrayHeapAllocator>::end();
