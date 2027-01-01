#pragma once
#include "bscore/bstevent.h"
#include "game/interface/pipboydatagroup.h"

class BSFixedString;
class PipboyObject;
class PipboyPlayerInfoData;
class PipboyThrottleManager;
struct PerkPointIncreaseEvent;
struct PlayerUpdateEvent;
template <class T> class BSTEventSource;
namespace ActorEquipManagerEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryItemEvent { struct Event; }
namespace BGSInventoryListEvent { struct Event; }
namespace HourPassed { struct Event; }
namespace LevelIncrease { struct Event; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }

class PipboyPlayerInfoData : public PipboyDataGroup, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
        public BSTEventSink<BGSInventoryListEvent::Event>, public BSTEventSink<ActorEquipManagerEvent::Event>,
        public BSTEventSink<LevelIncrease::Event>, public BSTEventSink<PerkPointIncreaseEvent>,
        public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSink<HourPassed::Event>,
        public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>, public BSTEventSink<PlayerUpdateEvent>,
        public BSTEventSink<BGSInventoryItemEvent::Event>, public BSTEventSink<PlayerActiveEffectChanged::Event>,
        public BSTEventSink<PlayerCharacterQuestEvent::Event>, public BSTEventSink<PlayerDifficultySettingChanged::Event> {
    PipboyPlayerInfoData(const PipboyPlayerInfoData &);
public:
    PipboyPlayerInfoData(PipboyThrottleManager &arThrottleManager, PipboyObject &arPlayerInfoObject);
    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
    const PipboyObject &QDataObject() const;
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event &,
                                              BSTEventSource<PlayerDifficultySettingChanged::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event &, BSTEventSource<PlayerCharacterQuestEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event &, BSTEventSource<PlayerActiveEffectChanged::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event &, BSTEventSource<BGSInventoryItemEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerUpdateEvent &, BSTEventSource<PlayerUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &,
                                              BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HourPassed::Event &, BSTEventSource<HourPassed::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent &,
                                              BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorEquipManagerEvent::Event &, BSTEventSource<ActorEquipManagerEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event &, BSTEventSource<BGSInventoryListEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
                                              BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PerkPointIncreaseEvent &, BSTEventSource<PerkPointIncreaseEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event &, BSTEventSource<LevelIncrease::Event> *);
private:
    void UpdateCarryWeightData();
    void UpdateWeaponData();
    void UpdateArmorData();
    void FillWeaponData();
    void FillArmorData();
    void UpdateGoldData();
    bool UpdateHPGain();
    void operator=(const PipboyPlayerInfoData &);
public:
    static const BSFixedString CurrentHealthKeySC;
    static const BSFixedString MaxHealthKeySC;
    static const BSFixedString InventoryEncumbranceKeySC;
    static const BSFixedString MaxInventoryEncumbranceKeySC;
    static const BSFixedString GoldKeySC;
    static const BSFixedString PerkPointsKeySC;
    static const BSFixedString ActionPointKeySC;
    static const BSFixedString MaxActionPointKeySC;
    static const BSFixedString LevelKeySC;
    static const BSFixedString ExperiencePercentKeySC;
    static const BSFixedString PlayerNameKeySC;
    static const BSFixedString DateMonthKeySC;
    static const BSFixedString DateDayKeySC;
    static const BSFixedString DateYearKeySC;
    static const BSFixedString TimeHourKeySC;
    static const BSFixedString TotalDamageKeySC;
    static const BSFixedString TotalResistKeySC;
    static const BSFixedString SlotResistKeySC;
    static const BSFixedString TypeKeySC;
    static const BSFixedString ValueKeySC;
    static const BSFixedString CurrentHPGainKeySC;
private:
    static const float UPDATE_THROTTLE_DELAY_MS;
    PipboyObject &rPlayerInfoObject;
};
