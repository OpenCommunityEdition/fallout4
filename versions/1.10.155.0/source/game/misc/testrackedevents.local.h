#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"

class BGSKeyword;
class BSFixedString;
template <class T> class BSTEventSource;
namespace ActorItemEquipped { struct Event; }
namespace ActorKill { struct Event; }
namespace BooksRead { struct Event; }
namespace ChestLooted { struct Event; }
namespace CriticalHitEvent { struct Event; }
namespace DaysPassed { struct Event; }
namespace DisarmedEvent { struct Event; }
namespace FatmanDeaths { struct Event; }
namespace FusionCoreConsumed { struct Event; }
namespace FusionCoreEjected { struct Event; }
namespace HoursPassed { struct Event; }
namespace InventoryInterface { struct CountChangedEvent; }
namespace InventoryKill { struct Event; }
namespace ItemCrafted { struct Event; }
namespace ItemPickpocketed { struct Event; }
namespace ItemSteal { struct Event; }
namespace JunkItemFound { struct Event; }
namespace LevelIncrease { struct Event; }
namespace MineDisarmed { struct Event; }
namespace MysteriousStrangerVisits { struct Event; }
namespace ObjectiveState { struct Event; }
namespace PlayerAddicted { struct Event; }
namespace QuestStatus { struct Event; }
namespace SpeechChallengeSucceeded { struct Event; }
namespace TESHarvestEvent { struct ItemHarvested; }
namespace TerminalHacked { struct Event; }
namespace TravelMarkerStateChange { struct Event; }
namespace Trespass { struct Event; }
namespace Workshop { struct ItemPlacedEvent; struct ItemScrappedEvent; }

namespace `anonymous-namespace' {

template <class T>
class MiscStatIncrementer : public BSTEventSink<T> {
    MiscStatIncrementer(const `anonymous-namespace'::MiscStatIncrementer<T> &);
public:
    MiscStatIncrementer(const BSFixedString &, bool);
    virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *);
private:
    `anonymous-namespace'::MiscStatIncrementer<T> & operator=(const `anonymous-namespace'::MiscStatIncrementer<T> &);
    const BSFixedString & rStatID;
    bool bShouldSendUpdateEvent;
};

struct HarvestToMiscStatHandler : public BSTEventSink<TESHarvestEvent::ItemHarvested> {
    virtual BSEventNotifyControl ProcessEvent(const TESHarvestEvent::ItemHarvested &, BSTEventSource<TESHarvestEvent::ItemHarvested> *);
};

struct ActorKillToMiscStatHandler : public BSTEventSink<ActorKill::Event> {
    ActorKillToMiscStatHandler();
    virtual BSEventNotifyControl ProcessEvent(const ActorKill::Event &, BSTEventSource<ActorKill::Event> *);
    BSContainer::ForEachResult operator()(const BGSKeyword *);
    bool bSpecialKeywordMatch;  // 0x8
};

struct ActorItemEquippedToMiscStatHandler : public BSTEventSink<ActorItemEquipped::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ActorItemEquipped::Event &, BSTEventSource<ActorItemEquipped::Event> *);
};

struct FusionCoreConsumedToMiscStatHandler : public BSTEventSink<FusionCoreConsumed::Event> {
    virtual BSEventNotifyControl ProcessEvent(const FusionCoreConsumed::Event &, BSTEventSource<FusionCoreConsumed::Event> *);
};

struct FusionCoreEjectedToMiscStatHandler : public BSTEventSink<FusionCoreEjected::Event> {
    virtual BSEventNotifyControl ProcessEvent(const FusionCoreEjected::Event &, BSTEventSource<FusionCoreEjected::Event> *);
};

struct PlayerAddictedToMiscStatHandler : public BSTEventSink<PlayerAddicted::Event> {
    virtual BSEventNotifyControl ProcessEvent(const PlayerAddicted::Event &, BSTEventSource<PlayerAddicted::Event> *);
};

struct BookReadToMiscStatHandler : public BSTEventSink<BooksRead::Event> {
    virtual BSEventNotifyControl ProcessEvent(const BooksRead::Event &, BSTEventSource<BooksRead::Event> *);
};

struct ChestLootedToMiscStatHandler : public BSTEventSink<ChestLooted::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ChestLooted::Event &, BSTEventSource<ChestLooted::Event> *);
};

struct InventoryToMiscStatHandler : public BSTEventSink<InventoryInterface::CountChangedEvent> {
    virtual BSEventNotifyControl ProcessEvent(const InventoryInterface::CountChangedEvent &, BSTEventSource<InventoryInterface::CountChangedEvent> *);
    void UpdateMaxGold();
};

struct JunkItemFoundStatHandler : public BSTEventSink<JunkItemFound::Event> {
    virtual BSEventNotifyControl ProcessEvent(const JunkItemFound::Event &, BSTEventSource<JunkItemFound::Event> *);
};

struct InventoryKillStatHandler : public BSTEventSink<InventoryKill::Event> {
    virtual BSEventNotifyControl ProcessEvent(const InventoryKill::Event &, BSTEventSource<InventoryKill::Event> *);
};

struct QuestStatusToMiscStatHandler : public BSTEventSink<QuestStatus::Event> {
    virtual BSEventNotifyControl ProcessEvent(const QuestStatus::Event &, BSTEventSource<QuestStatus::Event> *);
};

struct ObjectiveStateToMiscStatHandler : public BSTEventSink<ObjectiveState::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ObjectiveState::Event &, BSTEventSource<ObjectiveState::Event> *);
};

struct TrespassToMiscStatHandler : public BSTEventSink<Trespass::Event> {
    virtual BSEventNotifyControl ProcessEvent(const Trespass::Event &, BSTEventSource<Trespass::Event> *);
};

struct FatmanDeathsToMiscStatHandler : public BSTEventSink<FatmanDeaths::Event> {
    virtual BSEventNotifyControl ProcessEvent(const FatmanDeaths::Event &, BSTEventSource<FatmanDeaths::Event> *);
};

struct HoursPassedToMiscStatHandler : public BSTEventSink<HoursPassed::Event> {
    virtual BSEventNotifyControl ProcessEvent(const HoursPassed::Event &, BSTEventSource<HoursPassed::Event> *);
};

struct DaysPassedToMiscStatHandler : public BSTEventSink<DaysPassed::Event> {
    virtual BSEventNotifyControl ProcessEvent(const DaysPassed::Event &, BSTEventSource<DaysPassed::Event> *);
};

struct CriticalHitToMiscStatHandler : public BSTEventSink<CriticalHitEvent::Event> {
    virtual BSEventNotifyControl ProcessEvent(const CriticalHitEvent::Event &, BSTEventSource<CriticalHitEvent::Event> *);
};

struct DisarmedToMiscStatHandler : public BSTEventSink<DisarmedEvent::Event> {
    virtual BSEventNotifyControl ProcessEvent(const DisarmedEvent::Event &, BSTEventSource<DisarmedEvent::Event> *);
};

struct SpeechChallengeSucceededStatHandler : public BSTEventSink<SpeechChallengeSucceeded::Event> {
    virtual BSEventNotifyControl ProcessEvent(const SpeechChallengeSucceeded::Event &, BSTEventSource<SpeechChallengeSucceeded::Event> *);
};

struct ItemsPickpocketedToMiscStatHandler : public BSTEventSink<ItemPickpocketed::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ItemPickpocketed::Event &, BSTEventSource<ItemPickpocketed::Event> *);
};

struct TerminalsHackedToMiscStatHandler : public BSTEventSink<TerminalHacked::Event> {
    virtual BSEventNotifyControl ProcessEvent(const TerminalHacked::Event &, BSTEventSource<TerminalHacked::Event> *);
};

struct ItemsStolenToMiscStatHandler : public BSTEventSink<ItemSteal::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ItemSteal::Event &, BSTEventSource<ItemSteal::Event> *);
};

struct ItemCraftedToMiscStatHandler : public BSTEventSink<ItemCrafted::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ItemCrafted::Event &, BSTEventSource<ItemCrafted::Event> *);
};

struct ItemScrappedToMiscStatHandler : public BSTEventSink<Workshop::ItemScrappedEvent> {
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemScrappedEvent &, BSTEventSource<Workshop::ItemScrappedEvent> *);
};

struct ItemPlacedToMiscStatHandler : public BSTEventSink<Workshop::ItemPlacedEvent> {
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemPlacedEvent &, BSTEventSource<Workshop::ItemPlacedEvent> *);
};

struct MineDisarmedToMiscStatHandler : public BSTEventSink<MineDisarmed::Event> {
    virtual BSEventNotifyControl ProcessEvent(const MineDisarmed::Event &, BSTEventSource<MineDisarmed::Event> *);
};

struct MysteriousStrangerToMiscStatHandler : public BSTEventSink<MysteriousStrangerVisits::Event> {
    virtual BSEventNotifyControl ProcessEvent(const MysteriousStrangerVisits::Event &, BSTEventSource<MysteriousStrangerVisits::Event> *);
};

struct LevelIncreaseToMiscStatHandler : public BSTEventSink<LevelIncrease::Event> {
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event &, BSTEventSource<LevelIncrease::Event> *);
};

struct LocationDiscoveryMiscStatHandler : public BSTEventSink<TravelMarkerStateChange::Event> {
    virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event &, BSTEventSource<TravelMarkerStateChange::Event> *);
};

}  // namespace `anonymous-namespace'
