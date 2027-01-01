// The inline functions and templates of headers that the original's compiler wrote out for CombatTacticalUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimer;
struct __declspec(dllexport) CombatAutoUnlockSpinlock;
class __declspec(dllexport) CombatSuppressiveFireBehavior;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) BGSLoadedReferenceCollection;
class __declspec(dllexport) Actor;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) BGSAttractionRule;
class __declspec(dllexport) CombatSuppressiveFireRequest;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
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
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsattractionrule.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatcoverutilities.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void AllocateSufficient<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &>(unsigned int, unsigned int, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> const &, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> const &, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, bool &);
template bool CombatBlackboard::Get<CombatSuppressiveFireBehavior *>(CombatBlackboardKey<CombatSuppressiveFireBehavior *> const &, CombatSuppressiveFireBehavior *&) const;
template unsigned int CombatEventUtilities::GetEventID<CombatSuppressiveFireRequest const>();
template CombatSuppressiveFireBehavior ** CombatBehaviorStack::GetObjectA<CombatSuppressiveFireBehavior *>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatSuppressiveFireBehavior *>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatSuppressiveFireBehavior *>();
template bool CombatEventSource::IsEventRegistered<CombatSuppressiveFireRequest const>() const;
template bool CombatEventSource::IsEventRegistered<CombatSuppressiveFireRequest>() const;
template bool CombatEventSource::IsRegistered<CombatSuppressiveFireRequest const>(CombatDelegateBase const &) const;
template bool CombatEventSource::IsRegistered<CombatSuppressiveFireRequest>(CombatDelegateBase const &) const;
template void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatSuppressiveFireBehavior>(BGSLoadGameBuffer *, CombatSuppressiveFireBehavior *&);
template void CombatBlackboardUtilities::LoadObject<CombatSuppressiveFireBehavior *>(BGSLoadGameBuffer *, CombatSuppressiveFireBehavior *&);
template bool CombatEventSource::Notify<CombatSuppressiveFireRequest>(CombatSuppressiveFireRequest &);
template bool CombatEventSource::Notify<CombatSuppressiveFireRequest>(CombatSuppressiveFireRequest const &);
template void CombatController::NotifyGroupMembers<CombatSuppressiveFireRequest>(CombatSuppressiveFireRequest const &, Actor *);
template bool CombatEventSource::NotifyInternal<CombatSuppressiveFireRequest const>(CombatSuppressiveFireRequest const &);
template bool CombatEventSource::NotifyInternal<CombatSuppressiveFireRequest>(CombatSuppressiveFireRequest &);
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(CombatSuppressiveFireRequest const &, Actor *) const;
template void CombatBlackboard::Remove<CombatSuppressiveFireBehavior *>(CombatBlackboardKey<CombatSuppressiveFireBehavior *> const &);
template void CombatBlackboardUtilities::SaveObject<CombatSuppressiveFireBehavior *>(BGSSaveGameBuffer *, CombatSuppressiveFireBehavior *&);
template void CombatBlackboard::Set<CombatSuppressiveFireBehavior *>(CombatBlackboardKey<CombatSuppressiveFireBehavior *> const &, CombatSuppressiveFireBehavior *const &);
template unsigned int SortedInsert<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> &, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template AutoRegisterCombatObject<CombatSuppressiveFireBehavior>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSScrapArray<BSTTuple<BGSExplosion *, float>>::BSScrapArray();
template BSScrapArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::BSScrapArray();
template BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<float, CombatController *>>::BSTArrayConstIterator(BSTTuple<float, CombatController *> const *);
template BSTArrayConstIterator<BSTTuple<BGSExplosion *, float>>::BSTArrayConstIterator(BSTTuple<BGSExplosion *, float> const *);
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::BSTArrayConstIterator(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const *);
template BSTArrayIterator<BSTTuple<float, CombatController *>>::BSTArrayIterator(BSTTuple<float, CombatController *> *);
template BSTArrayIterator<BSTTuple<BGSExplosion *, float>>::BSTArrayIterator(BSTTuple<BGSExplosion *, float> *);
template BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::BSTArrayIterator(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> *);
template BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::BSTDerivedCreator();
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::BSTTuple(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::BSTTuple(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, float const &);
template CombatBlackboardKey<CombatSuppressiveFireBehavior *>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::CombatBlackboardMember(char const *);
template TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::SecondObjectSortingFunctor();
template AutoRegisterCombatObject<CombatSuppressiveFireBehavior>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<float, CombatController *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSExplosion *, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<float, CombatController *>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BGSExplosion *, float>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::~BSTArrayIterator();
template BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::~BSTDerivedCreator();
template CombatBlackboardKey<CombatSuppressiveFireBehavior *>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::~CombatBlackboardMember();
template bool BSTArrayConstIterator<BSTTuple<float, CombatController *>>::operator!=(BSTArrayConstIterator<BSTTuple<float, CombatController *>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSExplosion *, float>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSExplosion *, float>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::operator!=(BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> const &) const;
template BSTTuple<float, CombatController *> & BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const & BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<float, CombatController *> & BSTArrayIterator<BSTTuple<float, CombatController *>>::operator*() const;
template BSTTuple<BGSExplosion *, float> & BSTArrayIterator<BSTTuple<BGSExplosion *, float>>::operator*() const;
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> & BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::operator*() const;
template BSTArrayIterator<BSTTuple<float, CombatController *>> & BSTArrayIterator<BSTTuple<float, CombatController *>>::operator++();
template BSTArrayIterator<BSTTuple<BGSExplosion *, float>> & BSTArrayIterator<BSTTuple<BGSExplosion *, float>>::operator++();
template BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> & BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::operator++();
template void CombatDelegate<void (CombatSuppressiveFireRequest &)>::operator()(CombatSuppressiveFireRequest &) const;
template void CombatDelegate<void (CombatSuppressiveFireRequest const &)>::operator()(CombatSuppressiveFireRequest const &) const;
template int TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::operator()(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &) const;
template int TupleUtils::SecondObjectSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::operator()(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &) const;
template void BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::Clear(bool);
template CombatObjectBase * BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Create() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::CreateObject(void *) const;
template void BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::DestroyObject(void *) const;
template void BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::GetObjectSize() const;
template bool BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template bool BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::MergeObjects(void *, void const *) const;
template unsigned int BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatSuppressiveFireBehavior::*)() const, &CombatSuppressiveFireBehavior::QRequester>;
template struct Emit<const NiPointer<CombatSuppressiveFireBehavior> & (CombatSuppressiveFireRequest::*)() const, &CombatSuppressiveFireRequest::QSuppressiveFireBehavior>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatSuppressiveFireBehavior::*)() const, &CombatSuppressiveFireBehavior::QSuppressor>;
template struct Emit<BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator> & (CombatSuppressiveFireRequest::*)(), &CombatSuppressiveFireRequest::QSuppressorArray>;
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::SaveObject(BGSSaveGameBuffer *, void *) const;
template bool BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<float, CombatController *>, 16>::Swap(BSTTuple<float, CombatController *> *, BSTTuple<float, CombatController *> *);
template BSTArrayIterator<BSTTuple<float, CombatController *>> BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<BGSExplosion *, float>> BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<float, CombatController *>> BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<BGSExplosion *, float>> BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template void CombatBlackboardMember<CombatBlackboardMemberBase, CombatSuppressiveFireBehavior *>::DisplayDebugText(CombatDebugText const &, void *) const;
#endif
