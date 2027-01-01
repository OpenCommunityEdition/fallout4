// The inline functions and templates of headers that the original's compiler wrote out for Actor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/ai/package.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template bool BGSObjectInstance::operator!=<TESObjectWEAP>(TESObjectWEAP *) const;
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<BGSKeywordForm const *>(BGSKeywordForm const *);
template unsigned int BGSStoryEventManager::AddEvent<BGSAssualtActorEvent>(BGSAssualtActorEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSAttractionObject>(BGSAttractionObject const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSDiscoverDeadBodyEvent>(BGSDiscoverDeadBodyEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSHelloEvent>(BGSHelloEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSKillActorEvent>(BGSKillActorEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSTrespassEvent>(BGSTrespassEvent const &);
template unsigned int AddUnique<TESPackage *, BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, TESPackage *const &);
template CustomActorPackageData * BSBetaDyncast<CustomActorPackageData *, ActorPackageData *>(ActorPackageData *);
template void BSSwap<ACTOR_LOS_LOCATION>(ACTOR_LOS_LOCATION &, ACTOR_LOS_LOCATION &);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::ConstructItems<TESPackage *const &>(unsigned int, unsigned int, TESPackage *const &);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<BGSKeywordForm const *>(unsigned int, unsigned int, BGSKeywordForm const *);
template unsigned int Find<TESPackage *, ArrayEqualFunctor<TESPackage *, TESPackage *>, BSScrapArrayAllocator, TESPackage *>(BSTArray<TESPackage *, BSScrapArrayAllocator> const &, TESPackage *const &, unsigned int, ArrayEqualFunctor<TESPackage *, TESPackage *> const &);
template unsigned int Find<TESPackage *, ArrayEqualFunctor<TESPackage *, TESPackage const *>, BSTArrayHeapAllocator, TESPackage const *>(BSTArray<TESPackage *, BSTArrayHeapAllocator> const &, TESPackage const *const &, unsigned int, ArrayEqualFunctor<TESPackage *, TESPackage const *> const &);
template unsigned int Find<TESPackage *, BSScrapArrayAllocator, TESPackage *>(BSTArray<TESPackage *, BSScrapArrayAllocator> const &, TESPackage *const &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::ChangeMotionOnAttachments>(RagdollSystemUtils::ChangeMotionOnAttachments &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::RagdollInstanceCreated>(RagdollSystemUtils::RagdollInstanceCreated &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor>(RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::RemoveRagdollFromWorldFunctor>(RagdollSystemUtils::RemoveRagdollFromWorldFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetRagdollGraphSyncFunctor>(RagdollSystemUtils::SetRagdollGraphSyncFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetRagdollInWorldCacheValue>(RagdollSystemUtils::SetRagdollInWorldCacheValue &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::UpdateRagdollConstraintStateFunctor>(RagdollSystemUtils::UpdateRagdollConstraintStateFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::UpdateRagdollConstraints>(RagdollSystemUtils::UpdateRagdollConstraints &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingRequest> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<BSPathingRequest> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSPathingRequest> const *&) const;
template bool IsInArray<TESBoundObject *, ArrayEqualFunctor<TESBoundObject *, TESBoundObject *>, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> const &, TESBoundObject *const &, ArrayEqualFunctor<TESBoundObject *, TESBoundObject *> const &);
template bool IsInArray<TESBoundObject *, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> const &, TESBoundObject *const &);
template bool IsInArray<TESPackage *, ArrayEqualFunctor<TESPackage *, TESPackage *>, BSScrapArrayAllocator, TESPackage *>(BSTArray<TESPackage *, BSScrapArrayAllocator> const &, TESPackage *const &, ArrayEqualFunctor<TESPackage *, TESPackage *> const &);
template bool IsInArray<TESPackage *, ArrayEqualFunctor<TESPackage *, TESPackage const *>, BSTArrayHeapAllocator, TESPackage const *>(BSTArray<TESPackage *, BSTArrayHeapAllocator> const &, TESPackage const *const &, ArrayEqualFunctor<TESPackage *, TESPackage const *> const &);
template bool IsInArray<TESPackage *, BSScrapArrayAllocator, TESPackage *>(BSTArray<TESPackage *, BSScrapArrayAllocator> const &, TESPackage *const &);
template bool IsInArray<TESPackage *, BSTArrayHeapAllocator, TESPackage const *>(BSTArray<TESPackage *, BSTArrayHeapAllocator> const &, TESPackage const *const &);
template bool IsInObjectArena<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template bool IsInObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &);
template bool IsInObjectArena<BGSBodyPartDefs::LIMB_ENUM, ArrayEqualFunctor<BGSBodyPartDefs::LIMB_ENUM, BGSBodyPartDefs::LIMB_ENUM>, BSTObjectArenaScrapAlignAlloc<16>, BGSBodyPartDefs::LIMB_ENUM, 32>(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32> const &, BGSBodyPartDefs::LIMB_ENUM const &, ArrayEqualFunctor<BGSBodyPartDefs::LIMB_ENUM, BGSBodyPartDefs::LIMB_ENUM> const &);
template bool IsInObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, BGSBodyPartDefs::LIMB_ENUM, 32>(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32> const &, BGSBodyPartDefs::LIMB_ENUM const &);
template void BSAnimationGraphChannel::SetValue<int>(int const &);
template ACTOR_LOS_LOCATION && std::move<ACTOR_LOS_LOCATION &>(ACTOR_LOS_LOCATION &);
template BSScrapArray<TESBoundObject *>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<TESPackage *>::BSScrapArray<TESPackage *>();
template BSScrapArray<BSTTuple<unsigned int, unsigned int>>::BSScrapArray<BSTTuple<unsigned int, unsigned int>>();
template BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>::BSScrapArray(unsigned int);
template BSScrapArray<BGSObjectInstance>::BSScrapArray(unsigned int);
template BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<TESPackage *, BSScrapArrayAllocator>::BSTArray<TESPackage *, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::BSTArray<BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>();
template BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>();
template BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<BGSFootstepEvent> *>::BSTArrayConstIterator(BSTEventSink<BGSFootstepEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::BSTArrayConstIterator(BSTEventSink<MovementMessageUpdateRequestImmediate> *const *);
template BSTArrayConstIterator<IDLE_REPLAY_DELAY>::BSTArrayConstIterator(BSTArrayConstIterator<IDLE_REPLAY_DELAY> const &);
template BSTArrayConstIterator<BGSObjectInstance>::BSTArrayConstIterator(BGSObjectInstance const *);
template BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *>::BSTArrayIterator(BSTEventSink<BGSFootstepEvent> **);
template BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::BSTArrayIterator(BSTEventSink<MovementMessageUpdateRequestImmediate> **);
template BSTArrayIterator<IDLE_REPLAY_DELAY>::BSTArrayIterator(BSTArrayIterator<IDLE_REPLAY_DELAY> const &);
template BSTArrayIterator<BGSObjectInstance>::BSTArrayIterator(BGSObjectInstance *);
template BSTEventSource<MovementMessageUpdateRequestImmediate>::BSTEventSource<MovementMessageUpdateRequestImmediate>();
template BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>();
template BSTOptional<COMMAND_TYPE>::BSTOptional(COMMAND_TYPE const &);
template BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>();
template BSTValueEvent<COMMAND_TYPE>::BSTValueEvent(COMMAND_TYPE const &);
template BSTValueEvent<COMMAND_TYPE>::BSTValueEvent<COMMAND_TYPE>();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(BGSBodyPartDefs::LIMB_ENUM *, BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page *);
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &);
template BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>();
template BSTArray<TESPackage *, BSScrapArrayAllocator>::~BSTArray<TESPackage *, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>();
template BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::~BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>();
template BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::~BSTArray<BGSObjectInstance, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSFootstepEvent> *>::~BSTArrayConstIterator<BSTEventSink<BGSFootstepEvent> *>();
template BSTArrayConstIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::~BSTArrayConstIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>();
template BSTArrayConstIterator<BGSObjectInstance>::~BSTArrayConstIterator<BGSObjectInstance>();
template BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *>::~BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *>();
template BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::~BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>();
template BSTArrayIterator<BGSObjectInstance>::~BSTArrayIterator<BGSObjectInstance>();
template BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>();
template BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>();
template BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>::~BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>();
template BSTTuple<BSFixedString, float>::~BSTTuple<BSFixedString, float>();
template BSTArrayIterator<IDLE_REPLAY_DELAY> const & BSTArrayIterator<IDLE_REPLAY_DELAY>::operator=(BSTArrayIterator<IDLE_REPLAY_DELAY> const &);
template BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator=(IMovementParameters *);
template BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>::operator=(PathingRequestClosePoint *);
template bool BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>::operator==(IMovementPlayIdleResult const *) const;
template bool BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator==(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BGSFootstepEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSFootstepEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &) const;
template bool BSTArrayConstIterator<BGSObjectInstance>::operator!=(BSTArrayConstIterator<BGSObjectInstance> const &) const;
template bool BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>::operator!=(IMovementPlayIdleResult const *) const;
template bool BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator!=(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template TESFaction *& BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int);
template TESPackage *const & BSTArray<TESPackage *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const & BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template AnimationSpeedInformationTypes::RequestedSpeed & BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPathingLocation const & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::operator[](unsigned int) const;
template MovementMessageWarpToLocation const & BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESBoundObject * BGSObjectInstanceT<TESBoundObject>::operator->() const;
template AnimationSpeedContour * BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IMovementPlayIdleResult * BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTEventSink<BGSFootstepEvent> *& BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *>::operator*() const;
template BSTEventSink<MovementMessageUpdateRequestImmediate> *& BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::operator*() const;
template BGSObjectInstance & BSTArrayIterator<BGSObjectInstance>::operator*() const;
template BGSBodyPartDefs::LIMB_ENUM & BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *> & BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *> & BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *>::operator++();
template BSTArrayIterator<BGSObjectInstance> & BSTArrayIterator<BGSObjectInstance>::operator++();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator & BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<TESPackage *, TESPackage *>::operator()(TESPackage *const &, TESPackage *const &) const;
template bool ArrayEqualFunctor<TESPackage *, TESPackage const *>::operator()(TESPackage *const &, TESPackage const *const &) const;
template bool ArrayEqualFunctor<BGSBodyPartDefs::LIMB_ENUM, BGSBodyPartDefs::LIMB_ENUM>::operator()(BGSBodyPartDefs::LIMB_ENUM const &, BGSBodyPartDefs::LIMB_ENUM const &) const;
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<24>>::Add(float &&);
template unsigned int BSTArray<TESPackage *, BSScrapArrayAllocator>::Add(TESPackage *const &);
template unsigned int BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::Add(BGSObjectInstance &&);
template unsigned int BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Add(NiAVObject *const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<TESPackage *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::AddUninitialized();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Begin() const;
template void BSTArray<float, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<TESBoundObject *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<float, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingRequest> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSPathingRequest> const *>>>::GetAt(unsigned int const &, IBSTCreator<BSPathingRequest> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingRequest> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingRequest> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IBSTCreator<BSPathingRequest> const *&) const;
template IBSTCreator<BSPathingRequest> const * BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit>::GetFactory(unsigned int const &);
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::GetIndex(BSTArrayIterator<IDLE_REPLAY_DELAY>);
template AnimationSpeedInformationTypes::RequestedSpeed & BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingRequest> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template bool BSTArray<TESBoundObject *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESBoundObject *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTOptional<COMMAND_TYPE>::IsEqualValue(COMMAND_TYPE const &) const;
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSFootstepEvent>::Notify(BGSFootstepEvent const &);
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::Notify(MovementMessageUpdateRequestImmediate const &);
template BGSBodyPartDefs::LIMB_ENUM const * BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEndT(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template bool BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::QInitialized();
template BSPathEventManager & BSTSingletonSDM<BSPathEventManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSPathEventManager & BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager, BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>::QInstance();
template TESBoundObject * BGSObjectInstanceT<TESBoundObject>::QObject() const;
template void BSTSmartPointerIntrusiveRefCount<AnimationSpeedContour>::Release(AnimationSpeedContour *);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<IDLE_REPLAY_DELAY> BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::RemoveAt(BSTArrayIterator<IDLE_REPLAY_DELAY>);
template BSTArrayIterator<IDLE_REPLAY_DELAY> BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::RemoveFast(BSTArrayIterator<IDLE_REPLAY_DELAY>);
template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTOptional<COMMAND_TYPE>::SetValueIfDifferent(COMMAND_TYPE const &);
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *> BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *> BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESPackage *> BSTArray<TESPackage *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSObjectInstance> BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::begin();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::begin() const;
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::end();
template BSTArrayIterator<BSTEventSink<BGSFootstepEvent> *> BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MovementMessageUpdateRequestImmediate> *> BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TESPackage *> BSTArray<TESPackage *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BGSObjectInstance> BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::end();
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::end() const;
