// The inline functions and templates of headers that the original's compiler wrote out for MagicTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace ActiveEffectFactory { struct __declspec(dllexport) CheckTargetArgs; }
class __declspec(dllexport) MagicTarget;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) EnchantmentItem;
class __declspec(dllexport) ActiveEffectList;
class __declspec(dllexport) AlchemyItem;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) Actor;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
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
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/magictarget.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgslocalizedstring.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AlchemyItem * BSBetaDyncast<AlchemyItem *, MagicItem *>(MagicItem *);
template void BSTArray<ActiveEffect *, BSScrapArrayAllocator>::ConstructItems<ActiveEffect *const &>(unsigned int, unsigned int, ActiveEffect *const &);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ActiveEffect *>, BSTArrayHeapAllocator, ActiveEffect *>(BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, ActiveEffect *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ActiveEffect *> const &);
template unsigned int Find<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, ActiveEffect *>(BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, ActiveEffect *const &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<MagicTarget::DispelFromBoundObject>(MagicTarget::DispelFromBoundObject &);
template void ActiveEffectList::ForEach<MagicTarget::DispelFromBoundObject>(MagicTarget::DispelFromBoundObject &);
template void ActiveEffectList::ForEach<HasSameUsageEffect>(HasSameUsageEffect &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<ResetElapsedTimeMatchingEffects>(ResetElapsedTimeMatchingEffects &);
template void ActiveEffectList::ForEach<ResetElapsedTimeMatchingEffects>(ResetElapsedTimeMatchingEffects &);
template void ActiveEffectList::ForEach<DispelEffectFunctor>(DispelEffectFunctor &);
template void ActiveEffectList::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>(StartSpellHelpers::DoneEffectGatherFunctor &);
template void ActiveEffectList::ForEach<FindActiveEffectByIDFunctor>(FindActiveEffectByIDFunctor &);
template void ActiveEffectList::ForEach<FindEffectKeywordOnTargetFunctor>(FindEffectKeywordOnTargetFunctor &);
template void ActiveEffectList::ForEach<IsSpellTargetFunctor>(IsSpellTargetFunctor &);
template void ActiveEffectList::ForEach<IsSpellTypeTargetFunctor>(IsSpellTypeTargetFunctor &);
template void ActiveEffectList::ForEach<KeywordDispelFunctor>(KeywordDispelFunctor &);
template void ActiveEffectList::ForEach<StartSpellHelpers::SpellEffectGatherFunctor>(StartSpellHelpers::SpellEffectGatherFunctor &);
template void MagicTarget::ForEachActiveEffect<MagicTarget::DispelFromBoundObject>(MagicTarget::DispelFromBoundObject &);
template void MagicTarget::ForEachActiveEffect<HasSameUsageEffect>(HasSameUsageEffect &);
template void MagicTarget::ForEachActiveEffect<ResetElapsedTimeMatchingEffects>(ResetElapsedTimeMatchingEffects &);
template void MagicTarget::ForEachActiveEffect<DispelEffectFunctor>(DispelEffectFunctor &);
template void MagicTarget::ForEachActiveEffect<StartSpellHelpers::DoneEffectGatherFunctor>(StartSpellHelpers::DoneEffectGatherFunctor &);
template void MagicTarget::ForEachActiveEffect<FindActiveEffectByIDFunctor>(FindActiveEffectByIDFunctor &);
template void MagicTarget::ForEachActiveEffect<FindEffectKeywordOnTargetFunctor>(FindEffectKeywordOnTargetFunctor &);
template void MagicTarget::ForEachActiveEffect<IsSpellTargetFunctor>(IsSpellTargetFunctor &);
template void MagicTarget::ForEachActiveEffect<IsSpellTypeTargetFunctor>(IsSpellTypeTargetFunctor &);
template void MagicTarget::ForEachActiveEffect<KeywordDispelFunctor>(KeywordDispelFunctor &);
template void MagicTarget::ForEachActiveEffect<StartSpellHelpers::SpellEffectGatherFunctor>(StartSpellHelpers::SpellEffectGatherFunctor &);
template bool RemoveFirstEqual<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ActiveEffect *>, BSTArrayHeapAllocator, ActiveEffect *>(BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, ActiveEffect *const &, ArrayEqualFunctor<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ActiveEffect *> const &);
template bool RemoveFirstEqual<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, ActiveEffect *>(BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, ActiveEffect *const &);
template BSScrapArray<ActiveEffect *>::BSScrapArray(unsigned int);
template BSTArray<ActiveEffect *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<ActiveEffect *>::BSTArrayConstIterator(ActiveEffect *const *);
template BSTArrayConstIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<ActiveEffect *>::BSTArrayIterator(ActiveEffect **);
template BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<ActiveEffect *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<ActiveEffect *>::~BSTArrayConstIterator();
template BSTArrayIterator<ActiveEffect *>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::operator=(ActiveEffect *);
template bool BSTArrayConstIterator<ActiveEffect *>::operator!=(BSTArrayConstIterator<ActiveEffect *> const &) const;
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ActiveEffect *& BSTArrayIterator<ActiveEffect *>::operator*() const;
template BSTArrayIterator<ActiveEffect *> & BSTArrayIterator<ActiveEffect *>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, ActiveEffect *>::operator()(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &, ActiveEffect *const &) const;
template unsigned int BSTArray<ActiveEffect *, BSScrapArrayAllocator>::Add(ActiveEffect *const &);
template unsigned int BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &);
template struct Emit<void (MagicTarget::ResultsCollector::*)(), &MagicTarget::ResultsCollector::AddImmunity>;
template struct Emit<void (MagicTarget::ResultsCollector::*)(), &MagicTarget::ResultsCollector::AddNonTrivialEffect>;
template unsigned int BSTArray<ActiveEffect *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ActiveEffect *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ActiveEffect *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>);
template bool BSTArray<ActiveEffect *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<float (AlchemyItem::Data::*)() const, &AlchemyItem::Data::QAddictionChance>;
template struct Emit<const BGSLocalizedString & (AlchemyItem::Data::*)() const, &AlchemyItem::Data::QAddictionName>;
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>);
template BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveLast();
template bool BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<ActiveEffect *> BSTArray<ActiveEffect *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<ActiveEffect *> BSTArray<ActiveEffect *, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<KeywordDispelFunctor>(KeywordDispelFunctor &);
template ActiveEffect & BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MagicTarget::SpellDispelData(); }
#pragma inline_depth()
