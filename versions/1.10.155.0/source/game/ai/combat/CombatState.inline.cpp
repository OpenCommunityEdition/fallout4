// The inline functions and templates of headers that the original's compiler wrote out for CombatState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatUnreachableTarget;
class __declspec(dllexport) CombatUnreachableTargetAddedEvent;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatThreatMap;
class __declspec(dllexport) CombatThreat;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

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
template void CombatBlackboard::Set<BSTTuple<TESObjectREFR *, AITimeStamp>>(CombatBlackboardKey<BSTTuple<TESObjectREFR *, AITimeStamp>> const &, BSTTuple<TESObjectREFR *, AITimeStamp> const &);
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
template UnreachableLocation & BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template UnreachableLocation const & BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<CombatThreat>, CombatThreat *>;
template NiPointer<CombatThreat> const & BSTArrayConstIterator<NiPointer<CombatThreat>>::operator*() const;
template NiPointer<CombatThreat> & BSTArrayIterator<NiPointer<CombatThreat>>::operator*() const;
template BSTArrayConstIterator<NiPointer<CombatThreat>> & BSTArrayConstIterator<NiPointer<CombatThreat>>::operator++();
template BSTArrayIterator<NiPointer<CombatThreat>> & BSTArrayIterator<NiPointer<CombatThreat>>::operator++();
template bool ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>>::operator()(NiPointer<CombatThreat> const &, NiPointer<CombatThreat> const &) const;
template void CombatDelegate<void (CombatNewThreatEvent const &)>::operator()(CombatNewThreatEvent const &) const;
template void CombatDelegate<void (CombatUnreachableTargetAddedEvent const &)>::operator()(CombatUnreachableTargetAddedEvent const &) const;
template CombatThreat * NiPointer<CombatThreat>::Acquire(CombatThreat *);
template unsigned int BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::Add(NiPointer<CombatThreat> const &);
template unsigned int BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<CombatThreat> const & BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int CombatEventT<CombatNewThreatEvent>::QEventID();
template unsigned int CombatEventT<CombatUnreachableTargetAddedEvent>::QEventID();
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (CombatThreat::*)() const, &CombatThreat::QOwner>;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable<unsigned int, NiPointer<CombatThreat>>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CombatThreat>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CombatThreat>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatUnreachableTarget::*)() const, &CombatUnreachableTarget::QTarget>;
template void NiPointer<CombatThreat>::Release(CombatThreat *);
template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTTuple<TESObjectREFR *, AITimeStamp>::Set(BSTTuple<TESObjectREFR *, AITimeStamp> const &);
template bool BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<NiPointer<CombatThreat>> BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<NiPointer<CombatThreat>> BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<NiPointer<CombatThreat>> BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<NiPointer<CombatThreat>> BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int CombatBehaviorStack::GetObjectSize<BSTTuple<TESObjectREFR *, AITimeStamp>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<BSTTuple<TESObjectREFR *, AITimeStamp>>();
#endif
