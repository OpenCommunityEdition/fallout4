// The inline functions and templates of headers that the original's compiler wrote out for Actor_Magic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) ActorCPMEvent;
namespace SoulsTrapped { struct __declspec(dllexport) Event; }
namespace SpellsLearned { struct __declspec(dllexport) Event; }
class __declspec(dllexport) TESSpellList;
class __declspec(dllexport) SpellItem;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) BGSCureEvent;
class __declspec(dllexport) BGSInfectionEvent;
class __declspec(dllexport) BGSNewVoicePowerEvent;
class __declspec(dllexport) IngredientItem;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) CastPermanentMagicFunctor;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actor_magic.local.h"
#include "game/ai/aiprocess.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "shared/ai/actorvalue.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/ingredientitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BGSObjectInstance::operator==<TESBoundObject>(TESBoundObject *) const;
template unsigned int BGSStoryEventManager::AddEvent<BGSCureEvent>(BGSCureEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSInfectionEvent>(BGSInfectionEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSNewVoicePowerEvent>(BGSNewVoicePowerEvent const &);
template EnchantmentItem * BSBetaDyncast<EnchantmentItem *, MagicItem *>(MagicItem *);
template void BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<SoulsTrapped::Event> *const &>(unsigned int, unsigned int, BSTEventSink<SoulsTrapped::Event> *const &);
template void BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<SpellsLearned::Event> *const &>(unsigned int, unsigned int, BSTEventSink<SpellsLearned::Event> *const &);
template unsigned int Find<BSTEventSink<SoulsTrapped::Event> *, ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event> *, BSTEventSink<SoulsTrapped::Event> *>, BSTArrayHeapAllocator, BSTEventSink<SoulsTrapped::Event> *>(BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SoulsTrapped::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event> *, BSTEventSink<SoulsTrapped::Event> *> const &);
template unsigned int Find<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator, BSTEventSink<SoulsTrapped::Event> *>(BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SoulsTrapped::Event> *const &);
template unsigned int Find<BSTEventSink<SpellsLearned::Event> *, ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event> *, BSTEventSink<SpellsLearned::Event> *>, BSTArrayHeapAllocator, BSTEventSink<SpellsLearned::Event> *>(BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellsLearned::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event> *, BSTEventSink<SpellsLearned::Event> *> const &);
template unsigned int Find<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator, BSTEventSink<SpellsLearned::Event> *>(BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellsLearned::Event> *const &);
template unsigned int Find<SpellItem *, ArrayEqualFunctor<SpellItem *, SpellItem *>, BSTSmallArrayHeapAllocator<8>, SpellItem *>(BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>> const &, SpellItem *const &, unsigned int, ArrayEqualFunctor<SpellItem *, SpellItem *> const &);
template unsigned int Find<SpellItem *, BSTSmallArrayHeapAllocator<8>, SpellItem *>(BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>> const &, SpellItem *const &);
template void ActiveEffectList::ForEach<CanCastWornEnchantmentVisitor>(CanCastWornEnchantmentVisitor &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<CheckSummonedActorEffect>(CheckSummonedActorEffect &);
template void ActiveEffectList::ForEach<CheckSummonedActorEffect>(CheckSummonedActorEffect &);
template BSContainer::ForEachResult BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::ForEach<CastPermanentMagicFunctor>(CastPermanentMagicFunctor &);
template BSContainer::ForEachResult BSTArray<SpellItem *, BSTArrayHeapAllocator>::ForEach<CastPermanentMagicFunctor>(CastPermanentMagicFunctor &) const;
template void BGSInventoryList::ForEach<FindEquippedExtraFunctor>(FindEquippedExtraFunctor &) const;
template void MagicTarget::ForEachActiveEffect<CanCastWornEnchantmentVisitor>(CanCastWornEnchantmentVisitor &);
template void MagicTarget::ForEachActiveEffect<CheckSummonedActorEffect>(CheckSummonedActorEffect &);
template void TESObjectREFR::ForEachInventoryItem<FindEquippedExtraFunctor>(FindEquippedExtraFunctor &, bool) const;
template void TESSpellList::ForEachSpellItem<CastPermanentMagicFunctor>(CastPermanentMagicFunctor &);
template bool IsInArray<BSTEventSink<SoulsTrapped::Event> *, ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event> *, BSTEventSink<SoulsTrapped::Event> *>, BSTArrayHeapAllocator, BSTEventSink<SoulsTrapped::Event> *>(BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SoulsTrapped::Event> *const &, ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event> *, BSTEventSink<SoulsTrapped::Event> *> const &);
template bool IsInArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator, BSTEventSink<SoulsTrapped::Event> *>(BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SoulsTrapped::Event> *const &);
template bool IsInArray<BSTEventSink<SpellsLearned::Event> *, ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event> *, BSTEventSink<SpellsLearned::Event> *>, BSTArrayHeapAllocator, BSTEventSink<SpellsLearned::Event> *>(BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellsLearned::Event> *const &, ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event> *, BSTEventSink<SpellsLearned::Event> *> const &);
template bool IsInArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator, BSTEventSink<SpellsLearned::Event> *>(BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellsLearned::Event> *const &);
template BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ActorCPMEvent> *>::BSTArrayConstIterator(BSTEventSink<ActorCPMEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<SoulsTrapped::Event> *>::BSTArrayConstIterator(BSTEventSink<SoulsTrapped::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<SpellsLearned::Event> *>::BSTArrayConstIterator(BSTEventSink<SpellsLearned::Event> *const *);
template BSTArrayConstIterator<SpellItem *>::BSTArrayConstIterator(SpellItem *const *);
template BSTArrayIterator<BSTEventSink<ActorCPMEvent> *>::BSTArrayIterator(BSTEventSink<ActorCPMEvent> **);
template BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *>::BSTArrayIterator(BSTEventSink<SoulsTrapped::Event> **);
template BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *>::BSTArrayIterator(BSTEventSink<SpellsLearned::Event> **);
template BSTArrayIterator<SpellItem *>::BSTArrayIterator(SpellItem **);
template BSTEventSource<SoulsTrapped::Event>::BSTEventSource();
template BSTEventSource<SpellsLearned::Event>::BSTEventSource();
template BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ActorCPMEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<SoulsTrapped::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<SpellsLearned::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<SpellItem *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ActorCPMEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<SpellItem *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<ActorCPMEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ActorCPMEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<SoulsTrapped::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SoulsTrapped::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<SpellsLearned::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SpellsLearned::Event> *> const &) const;
template bool BSTArrayConstIterator<SpellItem *>::operator!=(BSTArrayConstIterator<SpellItem *> const &) const;
template BSTEventSink<SoulsTrapped::Event> *const & BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<SpellsLearned::Event> *const & BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SpellItem *const & BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template SpellItem *const & BSTArrayConstIterator<SpellItem *>::operator*() const;
template BSTEventSink<ActorCPMEvent> *& BSTArrayIterator<BSTEventSink<ActorCPMEvent> *>::operator*() const;
template BSTEventSink<SoulsTrapped::Event> *& BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *>::operator*() const;
template BSTEventSink<SpellsLearned::Event> *& BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *>::operator*() const;
template SpellItem *& BSTArrayIterator<SpellItem *>::operator*() const;
template BSTArrayConstIterator<SpellItem *> & BSTArrayConstIterator<SpellItem *>::operator++();
template BSTArrayIterator<BSTEventSink<ActorCPMEvent> *> & BSTArrayIterator<BSTEventSink<ActorCPMEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *> & BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *> & BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *>::operator++();
template BSTArrayIterator<SpellItem *> & BSTArrayIterator<SpellItem *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event> *, BSTEventSink<SoulsTrapped::Event> *>::operator()(BSTEventSink<SoulsTrapped::Event> *const &, BSTEventSink<SoulsTrapped::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event> *, BSTEventSink<SpellsLearned::Event> *>::operator()(BSTEventSink<SpellsLearned::Event> *const &, BSTEventSink<SpellsLearned::Event> *const &) const;
template bool ArrayEqualFunctor<SpellItem *, SpellItem *>::operator()(SpellItem *const &, SpellItem *const &) const;
template unsigned int BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<SoulsTrapped::Event> *const &);
template unsigned int BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<SpellsLearned::Event> *const &);
template unsigned int BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSSimpleList<SpellItem *>::IsEmpty() const;
template void BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ActorCPMEvent>::Notify(ActorCPMEvent const &);
template void BSTEventSource<SoulsTrapped::Event>::Notify(SoulsTrapped::Event const &);
template void BSTEventSource<SpellsLearned::Event>::Notify(SpellsLearned::Event const &);
template struct Emit<const BSTArray<SpellItem *, BSTArrayHeapAllocator> * (BGSRefAlias::*)() const, &BGSRefAlias::QAliasSpellArray>;
template void BSTEventSource<SoulsTrapped::Event>::RegisterSink(BSTEventSink<SoulsTrapped::Event> *);
template void BSTEventSource<SpellsLearned::Event>::RegisterSink(BSTEventSink<SpellsLearned::Event> *);
template void BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<SoulsTrapped::Event>::UnregisterSink(BSTEventSink<SoulsTrapped::Event> *);
template void BSTEventSource<SpellsLearned::Event>::UnregisterSink(BSTEventSink<SpellsLearned::Event> *);
template BSTArrayIterator<BSTEventSink<ActorCPMEvent> *> BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *> BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *> BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<SpellItem *> BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTArrayConstIterator<SpellItem *> BSTArray<SpellItem *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<ActorCPMEvent> *> BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<SoulsTrapped::Event> *> BSTArray<BSTEventSink<SoulsTrapped::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<SpellsLearned::Event> *> BSTArray<BSTEventSink<SpellsLearned::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<SpellItem *> BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::end();
template BSTArrayConstIterator<SpellItem *> BSTArray<SpellItem *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template void TESObjectREFR::ForEachEquippedItem<DispelWornItemEnchantsVisitor>(DispelWornItemEnchantsVisitor &) const;
template void TESObjectREFR::ForEachEquippedItem<FindEquippedWeaponMagicItemFunctor>(FindEquippedWeaponMagicItemFunctor &) const;
template void TESObjectREFR::ForEachEquippedItem<PreloadWornItemEnchantsVisitor>(PreloadWornItemEnchantsVisitor &) const;
template void TESObjectREFR::ForEachEquippedItem<UnloadWornItemEnchantsVisitor>(UnloadWornItemEnchantsVisitor &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(Actor::ForEachSpellVisitor *p) { p->Actor::ForEachSpellVisitor::~ForEachSpellVisitor(); }
#pragma inline_depth()
