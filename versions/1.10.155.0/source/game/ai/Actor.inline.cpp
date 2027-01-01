// The inline functions and templates of headers that the original's compiler wrote out for Actor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstfreelist.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/ai/movement/movementmessagemap.h"
#include "game/gameenums.h"
#include "shared/ai/package.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/pathfinding/searches/pathingrequestflytakeoff.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyTakeOff, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BGSObjectInstance::operator!=<TESObjectWEAP>(TESObjectWEAP *) const;
template BGSObjectInstance::operator TESObjectWEAP const *() const;
template BGSObjectInstance::operator AlchemyItem *() const;
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<BGSKeywordForm const *>(BGSKeywordForm const *);
template unsigned int BGSStoryEventManager::AddEvent<BGSAssualtActorEvent>(BGSAssualtActorEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSAttractionObject>(BGSAttractionObject const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSDiscoverDeadBodyEvent>(BGSDiscoverDeadBodyEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSHelloEvent>(BGSHelloEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSKillActorEvent>(BGSKillActorEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSTrespassEvent>(BGSTrespassEvent const &);
template unsigned int AddUnique<TESPackage *, BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, TESPackage *const &);
template void AllocateSufficient<SpellItem *, BSTSmallArrayHeapAllocator<8>>(BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>> &, unsigned int);
template CustomActorPackageData * BSBetaDyncast<CustomActorPackageData *, ActorPackageData *>(ActorPackageData *);
template void BSSwap<ACTOR_LOS_LOCATION>(ACTOR_LOS_LOCATION &, ACTOR_LOS_LOCATION &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage>>, 16>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage>>, 16>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage>>, 16>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::ConstructItems<SpellItem *const &>(unsigned int, unsigned int, SpellItem *const &);
template void BSTArray<TESPackage *, BSScrapArrayAllocator>::ConstructItems<TESPackage *const &>(unsigned int, unsigned int, TESPackage *const &);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<BGSKeywordForm const *>(unsigned int, unsigned int, BGSKeywordForm const *);
template unsigned int Find<TESPackage *, ArrayEqualFunctor<TESPackage *, TESPackage *>, BSScrapArrayAllocator, TESPackage *>(BSTArray<TESPackage *, BSScrapArrayAllocator> const &, TESPackage *const &, unsigned int, ArrayEqualFunctor<TESPackage *, TESPackage *> const &);
template unsigned int Find<TESPackage *, ArrayEqualFunctor<TESPackage *, TESPackage const *>, BSTArrayHeapAllocator, TESPackage const *>(BSTArray<TESPackage *, BSTArrayHeapAllocator> const &, TESPackage const *const &, unsigned int, ArrayEqualFunctor<TESPackage *, TESPackage const *> const &);
template unsigned int Find<TESPackage *, BSScrapArrayAllocator, TESPackage *>(BSTArray<TESPackage *, BSScrapArrayAllocator> const &, TESPackage *const &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::IsQuestObjectFunctor>(BGSInventoryList::IsQuestObjectFunctor &) const;
template void BGSInventoryList::ForEach<BGSInventoryList::IsQuestObjectFunctor>(BGSInventoryList::IsQuestObjectFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage>>, 16>>::GetAt<BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *>(BSTScatterTableEntry<unsigned int, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingRequest> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingRequest> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<BSPathingRequest> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingRequest> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSPathingRequest> const *&) const;
template unsigned int CombatEventUtilities::GetEventID<CombatAnimationEvent const>();
template bool CombatEventSource::IsEventRegistered<CombatAnimationEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatNonSupportContactEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatPathStartedEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatAnimationEvent>() const;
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
