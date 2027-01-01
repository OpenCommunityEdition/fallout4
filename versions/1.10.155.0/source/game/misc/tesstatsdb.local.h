#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bssystemutilities/bscommandlinehandler.h"
#include "shared/tesforms/character/bgsperk.h"

struct PerkRankData;
namespace Activation { struct Event; }
namespace ActorKill { struct Event; }
namespace Bleedout { struct Event; }
namespace DBNotify { class NotifyPerksOnLoad; }
namespace InventoryInterface { struct CountChangedEvent; }
namespace LevelIncrease { struct Event; }
namespace MainStatus { struct StageEvent; }
namespace PerkAdded { struct Event; }
namespace QuestStatus { struct Event; }
namespace TESHarvestEvent { struct ItemHarvested; }

namespace {

class StatTrackingCmdLine : public ICommandLineHandler, public BSTEventSink<MainStatus::StageEvent> {
public:
    StatTrackingCmdLine();
    virtual ~StatTrackingCmdLine();
    virtual void Process(const char *);
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
    bool QRunning() const;
    const char *QExeName() const;
private:
    char pBatchToRun[260];
    const char *pExeName;
};

struct AutoDMer {
    AutoDMer();
    ~AutoDMer();
};

}  // namespace

namespace DBNotify {

class NotifyPerksOnLoad : public PerkRankVisitor {
    NotifyPerksOnLoad(const DBNotify::NotifyPerksOnLoad &);
public:
    NotifyPerksOnLoad();
    virtual BSContainer::ForEachResult operator()(PerkRankData *apPerkRank);
private:
    DBNotify::NotifyPerksOnLoad &operator=(const DBNotify::NotifyPerksOnLoad &);
};

}  // namespace DBNotify

namespace {

struct HarvestToDBHandler : public BSTEventSink<TESHarvestEvent::ItemHarvested> {
    virtual BSEventNotifyControl ProcessEvent(const TESHarvestEvent::ItemHarvested &, BSTEventSource<TESHarvestEvent::ItemHarvested> *);
};

struct InventoryToDBHandler : public BSTEventSink<InventoryInterface::CountChangedEvent> {
    virtual BSEventNotifyControl ProcessEvent(const InventoryInterface::CountChangedEvent &, BSTEventSource<InventoryInterface::CountChangedEvent> *);
};

struct LevelIncreaseToDBHandler : public BSTEventSink<LevelIncrease::Event> {
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event &, BSTEventSource<LevelIncrease::Event> *);
};

struct PerkAddToDBHandler : public BSTEventSink<PerkAdded::Event> {
    virtual BSEventNotifyControl ProcessEvent(const PerkAdded::Event &, BSTEventSource<PerkAdded::Event> *);
};

struct ActorKillToDBHandler : public BSTEventSink<ActorKill::Event> {
    virtual BSEventNotifyControl ProcessEvent(const ActorKill::Event &, BSTEventSource<ActorKill::Event> *);
};

struct PlayerBleedoutToDBHandler : public BSTEventSink<Bleedout::Event> {
    virtual BSEventNotifyControl ProcessEvent(const Bleedout::Event &, BSTEventSource<Bleedout::Event> *);
};

struct QuestStatusToDBHandler : public BSTEventSink<QuestStatus::Event> {
    virtual BSEventNotifyControl ProcessEvent(const QuestStatus::Event &, BSTEventSource<QuestStatus::Event> *);
};

struct ActivationToDBHandler : public BSTEventSink<Activation::Event> {
    virtual BSEventNotifyControl ProcessEvent(const Activation::Event &, BSTEventSource<Activation::Event> *);
};

}  // namespace
