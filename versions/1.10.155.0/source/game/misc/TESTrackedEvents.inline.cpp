// The inline functions and templates of headers that the original's compiler wrote out for TESTrackedEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSQuestObjective;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstevent.h"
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
#include "game/ai/actor.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/lockpickingmenu.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "game/misc/calendar.h"
#include "game/misc/testrackedevents.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobjectbook.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesworldspace.h"

template SpellItem * BGSDefaultObject::QFormT<SpellItem>() const;
template TESWorldSpace * BGSDefaultObject::QFormT<TESWorldSpace>() const;
template BSTEventSink<InventoryInterface::CountChangedEvent>::~BSTEventSink();
template BSTEventSink<ActorKill::Event>::~BSTEventSink();
template BSTEventSink<AssaultCrime::Event>::~BSTEventSink();
template BSTEventSink<BobbleheadCollected::Event>::~BSTEventSink();
template BSTEventSink<BooksRead::Event>::~BSTEventSink();
template BSTEventSink<ChestLooted::Event>::~BSTEventSink();
template BSTEventSink<CorpseEaten::Event>::~BSTEventSink();
template BSTEventSink<CriticalHitEvent::Event>::~BSTEventSink();
template BSTEventSink<DaysPassed::Event>::~BSTEventSink();
template BSTEventSink<DisarmedEvent::Event>::~BSTEventSink();
template BSTEventSink<FatmanDeaths::Event>::~BSTEventSink();
template BSTEventSink<FusionCoreConsumed::Event>::~BSTEventSink();
template BSTEventSink<FusionCoreEjected::Event>::~BSTEventSink();
template BSTEventSink<HoursPassed::Event>::~BSTEventSink();
template BSTEventSink<InventoryKill::Event>::~BSTEventSink();
template BSTEventSink<InvestmentMade::Event>::~BSTEventSink();
template BSTEventSink<ItemCrafted::Event>::~BSTEventSink();
template BSTEventSink<ItemPickpocketed::Event>::~BSTEventSink();
template BSTEventSink<ItemSteal::Event>::~BSTEventSink();
template BSTEventSink<JunkItemFound::Event>::~BSTEventSink();
template BSTEventSink<LocationCleared::Event>::~BSTEventSink();
template BSTEventSink<LocksPicked::Event>::~BSTEventSink();
template BSTEventSink<MineDisarmed::Event>::~BSTEventSink();
template BSTEventSink<MurderCrime::Event>::~BSTEventSink();
template BSTEventSink<MysteriousStrangerVisits::Event>::~BSTEventSink();
template BSTEventSink<ObjectiveState::Event>::~BSTEventSink();
template BSTEventSink<PlayerAddicted::Event>::~BSTEventSink();
template BSTEventSink<QuestStatus::Event>::~BSTEventSink();
template BSTEventSink<RicochetHit::Event>::~BSTEventSink();
template BSTEventSink<SandmanKill::Event>::~BSTEventSink();
template BSTEventSink<SpeechChallengeSucceeded::Event>::~BSTEventSink();
template BSTEventSink<TerminalHacked::Event>::~BSTEventSink();
template BSTEventSink<Trespass::Event>::~BSTEventSink();
template BSTEventSink<Workshop::ItemPlacedEvent>::~BSTEventSink();
template BSTEventSink<Workshop::ItemScrappedEvent>::~BSTEventSink();
template void BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
template void BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink(BSTEventSink<InventoryInterface::CountChangedEvent> *);
