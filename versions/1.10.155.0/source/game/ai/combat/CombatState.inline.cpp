// The inline functions and templates of headers that the original's compiler wrote out for CombatState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::Add<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BGSWorldLocation, float>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BGSWorldLocation, float);
template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<CombatThreat> const &>(unsigned int, unsigned int, NiPointer<CombatThreat> const &);
template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BGSWorldLocation, float>(unsigned int, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BGSWorldLocation, float);
template bool BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::CopyTo<NiPointer<CombatThreat>, BSTArrayHeapAllocator>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<NiPointer<CombatThreat>, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>>, BSTArrayHeapAllocator, NiPointer<CombatThreat>>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> const &, NiPointer<CombatThreat> const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>> const &);
template unsigned int CombatEventUtilities::GetEventID<CombatNewThreatEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatUnreachableTargetAddedEvent const>();
template BSTTuple<TESObjectREFR *, AITimeStamp> * CombatBehaviorStack::GetObjectA<BSTTuple<TESObjectREFR *, AITimeStamp>>(unsigned int) const;
template bool CombatEventSource::IsEventRegistered<CombatNewThreatEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatUnreachableTargetAddedEvent const>() const;
template bool IsInArray<NiPointer<CombatThreat>, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>>, BSTArrayHeapAllocator, NiPointer<CombatThreat>>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> const &, NiPointer<CombatThreat> const &, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>> const &);
template bool IsInArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator, NiPointer<CombatThreat>>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> const &, NiPointer<CombatThreat> const &);
template bool CombatEventSource::IsRegistered<CombatNewThreatEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::IsRegistered<CombatUnreachableTargetAddedEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::Notify<CombatNewThreatEvent>(CombatNewThreatEvent const &);
template bool CombatEventSource::Notify<CombatUnreachableTargetAddedEvent>(CombatUnreachableTargetAddedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatNewThreatEvent const>(CombatNewThreatEvent const &);
template bool CombatEventSource::NotifyInternal<CombatUnreachableTargetAddedEvent const>(CombatUnreachableTargetAddedEvent const &);
template BSScrapArray<NiPointer<CombatThreat>>::BSScrapArray();
template BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<CombatThreat>>::BSTArrayConstIterator(NiPointer<CombatThreat> const *);
template BSTArrayIterator<NiPointer<CombatThreat>>::BSTArrayIterator(NiPointer<CombatThreat> *);
template BSTTuple<TESObjectREFR *, AITimeStamp>::BSTTuple(TESObjectREFR *const &, AITimeStamp const &);
template NiPointer<CombatThreat>::NiPointer(NiPointer<CombatThreat> const &);
template NiPointer<CombatThreat>::NiPointer(CombatThreat *);
template NiPointer<CombatThreat>::NiPointer();
template BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<CombatThreat>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<CombatThreat>>::~BSTArrayIterator();
template NiPointer<CombatThreat>::~NiPointer();
template BSTTuple<TESObjectREFR *, AITimeStamp> & BSTTuple<TESObjectREFR *, AITimeStamp>::operator=(BSTTuple<TESObjectREFR *, AITimeStamp> const &);
template NiPointer<CombatThreat> & NiPointer<CombatThreat>::operator=(NiPointer<CombatThreat> const &);
template NiPointer<CombatThreat> & NiPointer<CombatThreat>::operator=(CombatThreat *);
template bool NiPointer<CombatThreat>::operator==(NiPointer<CombatThreat> const &) const;
template bool BSTArrayConstIterator<NiPointer<CombatThreat>>::operator!=(BSTArrayConstIterator<NiPointer<CombatThreat>> const &) const;
template NiPointer<CombatThreat> & BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<CombatThreat> const & BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatUnreachableTarget & BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatUnreachableTarget const & BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::operator[](unsigned int) const;

#ifdef BETAVERSION
template unsigned int CombatBehaviorStack::GetObjectSize<BSTTuple<TESObjectREFR *, AITimeStamp>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<BSTTuple<TESObjectREFR *, AITimeStamp>>();
#endif
