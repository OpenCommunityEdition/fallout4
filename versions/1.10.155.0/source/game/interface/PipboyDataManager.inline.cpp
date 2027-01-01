// The inline functions and templates of headers that the original's compiler wrote out for PipboyDataManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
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
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/specialmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboyobject.h"
#include "game/magic/activeeffect.h"
#include "game/misc/calendar.h"
#include "game/misc/radiomanager.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

template PipboyArray & PipboyObject::CreateMember<PipboyArray>(BSFixedString const &);
template PipboyObject & PipboyObject::CreateMember<PipboyObject>(BSFixedString const &);
template void BSTScatterTableBase<BSTScatterTableTraits<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (int const &, PipboyInventoryData::ItemEntry *const &)>(void (&)(int const &, PipboyInventoryData::ItemEntry *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, PipboyObject *const &)>(void (&)(unsigned int const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MagicItem *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (MagicItem *const &, PipboyObject *const &)>(void (&)(MagicItem *const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSComponent const *const &, PipboyObject *const &)>(void (&)(BGSComponent const *const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (MapMarkerData const *const &, PipboyObject *const &)>(void (&)(MapMarkerData const *const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *, unsigned __int64>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSTTuple<TESQuest *, unsigned __int64> const &, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *const &)>(void (&)(BSTTuple<TESQuest *, unsigned __int64> const &, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, PipboyObject *const &)>(void (&)(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &, PipboyObject *const &)>(void (&)(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, PipboyObject *const &)>(void (&)(BSFixedString const &, PipboyObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringCS const &, int (*const &)(TESObjectREFR const &))>(void (&)(BSFixedStringCS const &, int (*const &)(TESObjectREFR const &)), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringCS const &, unsigned int (*const &)(TESObjectREFR const &))>(void (&)(BSFixedStringCS const &, unsigned int (*const &)(TESObjectREFR const &)), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (ENUM_FORM_ID const &, ENUM_FORM_ID const &)>(void (&)(ENUM_FORM_ID const &, ENUM_FORM_ID const &), bool);
template BSTSingletonSDM<PipboyDataManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager, BSTSingletonSDMOpStaticBuffer<PipboyDataManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PipboyDataManager>::BSTSingletonSDMOpStaticBuffer();
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *>::~AsKeyStorage();
template BSTArray<PipboyObject *, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<int, PipboyInventoryData::ItemEntry *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<MagicItem *, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, PipboyObject *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedStringCS, int (*)(TESObjectREFR const &)>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &)>::~BSTDefaultScatterTable();
template BSTEventSink<ActorValueEvents::ActorValueChangedEvent>::~BSTEventSink();
template BSTEventSink<BGSActorCellEvent>::~BSTEventSink();
template BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>::~BSTEventSink();
template BSTEventSink<ActorEquipManagerEvent::Event>::~BSTEventSink();
template BSTEventSink<ActorItemEquipped::Event>::~BSTEventSink();
template BSTEventSink<BGSInventoryItemEvent::Event>::~BSTEventSink();
template BSTEventSink<CustomMarkerUpdate::Event>::~BSTEventSink();
template BSTEventSink<HolotapeStateChanged::Event>::~BSTEventSink();
template BSTEventSink<HourPassed::Event>::~BSTEventSink();
template BSTEventSink<LevelIncrease::Event>::~BSTEventSink();
template BSTEventSink<LoadingStatusChanged::Event>::~BSTEventSink();
template BSTEventSink<LocalMapCameraUpdate::Event>::~BSTEventSink();
template BSTEventSink<LocationMarkerArrayUpdate::Event>::~BSTEventSink();
template BSTEventSink<PlayerCharacterQuestEvent::Event>::~BSTEventSink();
template BSTEventSink<PlayerDifficultySettingChanged::Event>::~BSTEventSink();
template BSTEventSink<PlayerInDialogueChanged::Event>::~BSTEventSink();
template BSTEventSink<PlayerLifeStateChanged::Event>::~BSTEventSink();
template BSTEventSink<TESQuestEvent::Event>::~BSTEventSink();
template BSTEventSink<TravelMarkerStateChange::Event>::~BSTEventSink();
template BSTEventSink<InventoryInterface::FavoriteChangedEvent>::~BSTEventSink();
template BSTEventSink<SPECIALMenuEvent::NameChangedEvent>::~BSTEventSink();
template BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>::~BSTEventSink();
template BSTEventSink<PerkPointIncreaseEvent>::~BSTEventSink();
template BSTEventSink<PerkValueEvents::PerkValueChangedEvent>::~BSTEventSink();
template BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>::~BSTEventSink();
template BSTEventSink<RadioManager::PipboyRadioTuningEvent>::~BSTEventSink();
template BSTEventSink<PlayerUpdateEvent>::~BSTEventSink();
template BSTEventSink<TESLocationClearedEvent>::~BSTEventSink();
template BSTEventSink<TESTrackedStatsEvent>::~BSTEventSink();
template BSTEventSink<Workshop::WorkshopModeEvent>::~BSTEventSink();
template BSTHashMap<int, PipboyInventoryData::ItemEntry *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<MagicItem *, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BGSComponent const *, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<MapMarkerData const *, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, PipboyObject *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<int, PipboyInventoryData::ItemEntry *, BSTDefaultScatterTable<int, PipboyInventoryData::ItemEntry *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, PipboyObject *, BSTDefaultScatterTable<unsigned int, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<MagicItem *, PipboyObject *, BSTDefaultScatterTable<MagicItem *, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<MapMarkerData const *, PipboyObject *, BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, BSTDefaultScatterTable<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, PipboyObject *, BSTDefaultScatterTable<BSFixedString, PipboyObject *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, int (*)(TESObjectREFR const &), BSTDefaultScatterTable<BSFixedStringCS, int (*)(TESObjectREFR const &)>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), BSTDefaultScatterTable<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &)>>>::~BSTHashMapBase();
template BSTScatterTable<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MagicItem *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *, unsigned __int64>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<MagicItem *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BGSComponent const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<MapMarkerData const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *, unsigned __int64>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BSFixedStringCS>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, PipboyObject *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, int (*)(TESObjectREFR const &)>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &)>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MagicItem *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *, unsigned __int64>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<ENUM_FORM_ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<ENUM_FORM_ID, ENUM_FORM_ID>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<PipboyDataManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager, BSTSingletonSDMOpStaticBuffer<PipboyDataManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PipboyDataManager>::~BSTSingletonSDMOpStaticBuffer();
template void BSTArray<PipboyObject *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MagicItem *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *, unsigned __int64>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy> *);
template void BSTArray<PipboyObject *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(int const &, PipboyInventoryData::ItemEntry *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MagicItem *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(MagicItem *const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSComponent const *const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(MapMarkerData const *const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *, unsigned __int64>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSTTuple<TESQuest *, unsigned __int64> const &, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedStringCS const &, int (*const &)(TESObjectREFR const &));
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedStringCS const &, unsigned int (*const &)(TESObjectREFR const &));
template void BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(ENUM_FORM_ID const &, ENUM_FORM_ID const &);
template int const & BSTScatterTableDefaultKVStorage<int, PipboyInventoryData::ItemEntry *>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, PipboyObject *>::QKey() const;
template MagicItem *const & BSTScatterTableDefaultKVStorage<MagicItem *, PipboyObject *>::QKey() const;
template BGSComponent const *const & BSTScatterTableDefaultKVStorage<BGSComponent const *, PipboyObject *>::QKey() const;
template BSTTuple<TESQuest *, unsigned __int64> const & BSTScatterTableDefaultKVStorage<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *>::QKey() const;
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableDefaultKVStorage<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, PipboyObject *>::QKey() const;
template BSFixedStringCS const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, int (*)(TESObjectREFR const &)>::QKey() const;
template BSFixedStringCS const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &)>::QKey() const;
template int const & BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template MagicItem *const & BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSComponent const *const & BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTTuple<TESQuest *, unsigned __int64> const & BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedStringCS const & BSTScatterTableEntry<BSFixedStringCS, int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedStringCS const & BSTScatterTableEntry<BSFixedStringCS, unsigned int (*)(TESObjectREFR const &), ::BSTScatterTableDefaultKVStorage>::QKey() const;
template ENUM_FORM_ID const & BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>::QKey() const;
template ENUM_FORM_ID const & BSTSetKeyValuePolicy<ENUM_FORM_ID, ENUM_FORM_ID>::QKey() const;
template PipboyInventoryData::ItemEntry *const & BSTScatterTableDefaultKVStorage<int, PipboyInventoryData::ItemEntry *>::QValue() const;
template PipboyObject *const & BSTScatterTableDefaultKVStorage<unsigned int, PipboyObject *>::QValue() const;
template PipboyObject *const & BSTScatterTableDefaultKVStorage<MagicItem *, PipboyObject *>::QValue() const;
template PipboyObject *const & BSTScatterTableDefaultKVStorage<BGSComponent const *, PipboyObject *>::QValue() const;
template BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *>::QValue() const;
template PipboyObject *const & BSTScatterTableDefaultKVStorage<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *>::QValue() const;
template PipboyObject *const & BSTScatterTableDefaultKVStorage<BSFixedString, PipboyObject *>::QValue() const;
template PipboyInventoryData::ItemEntry *const & BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<unsigned int, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<MagicItem *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<BGSComponent const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<BSFixedString, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template ENUM_FORM_ID const & BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, ::BSTSetKeyValuePolicy>::QValue() const;
template ENUM_FORM_ID const & BSTSetKeyValuePolicy<ENUM_FORM_ID, ENUM_FORM_ID>::QValue() const;
template void BSTEventSource<PipboyValueChangedEvent>::RegisterSink(BSTEventSink<PipboyValueChangedEvent> *);
template void BSTEventSource<PipboyValueChangedEvent>::UnregisterSink(BSTEventSink<PipboyValueChangedEvent> *);
