#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "game/interface/pipboydatagroup.h"

class ActiveEffect;
class ActorValueInfo;
class BSFixedString;
class ConditionBoyEvent;
class MagicItem;
class PipboyArray;
class PipboyObject;
class PipboyStatsData;
class PipboyThrottleManager;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T> struct PipboyThrottleSettings;
namespace ActorItemEquipped { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryItemEvent { struct Event; }
namespace BGSInventoryListEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }

class PipboyStatsData : public PipboyDataGroup, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
        public BSTEventSink<BGSInventoryListEvent::Event>, public BSTEventSink<PlayerActiveEffectChanged::Event>,
        public BSTEventSink<ConditionBoyEvent>, public BSTEventSink<ActorItemEquipped::Event>,
        public BSTEventSink<BGSInventoryItemEvent::Event> {
public:
    class PopulateActiveEffectsFunctor {
        PopulateActiveEffectsFunctor(const PipboyStatsData::PopulateActiveEffectsFunctor &arStatsData);
    public:
        PopulateActiveEffectsFunctor(PipboyStatsData &arStatsData);
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    private:
        PipboyStatsData::PopulateActiveEffectsFunctor &operator=(const PipboyStatsData::PopulateActiveEffectsFunctor &);
        PipboyStatsData &rStatsData;
    };
private:
    PipboyStatsData(const PipboyStatsData &);
public:
    PipboyStatsData(PipboyThrottleManager &arThrottleManager, PipboyObject &arStatsObject);
    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
    const PipboyObject &QStatsObject() const { return rPlayerStatsObject; }
    const PipboyArray *QActiveEffects() const { return pActiveEffectsArray; }
protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event &, BSTEventSource<BGSInventoryItemEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorItemEquipped::Event &, BSTEventSource<ActorItemEquipped::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const ConditionBoyEvent &, BSTEventSource<ConditionBoyEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event &, BSTEventSource<PlayerActiveEffectChanged::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event &, BSTEventSource<BGSInventoryListEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
                                              BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
private:
    void CreateEntry(const ActorValueInfo &arActorValue, PipboyThrottleSettings<float> &arThrottleSettings);
    void UpdateEntry(const ActorValueInfo &arActorValue);
    const BSFixedString &GetKeyByActorValue(const ActorValueInfo &arActorValue);
    void PopulateActiveEffects();
    void AddEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    void RemoveEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    void UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    void operator=(const PipboyStatsData &);
public:
    static const BSFixedString HeadConditionKeySC;
    static const BSFixedString TorsoConditionKeySC;
    static const BSFixedString LArmConditionKeySC;
    static const BSFixedString RArmConditionKeySC;
    static const BSFixedString LLegConditionKeySC;
    static const BSFixedString RLegConditionKeySC;
    static const BSFixedString HeadFlagKeySC;
    static const BSFixedString BodyFlagKeySC;
    static const BSFixedString StimpakCountKeySC;
    static const BSFixedString RadawayCountKeySC;
    static const BSFixedString DefaultConditionKeySC;
    static const BSFixedString ActiveEffectsKeySC;
    static const BSFixedString ActiveEffectSourceNameKeySC;
    static const BSFixedString ActiveEffectTypeKeySC;
    static const BSFixedString ActiveEffectsArrayKeySC;
    static const BSFixedString ActiveEffectEntryNameKeySC;
    static const BSFixedString ActiveEffectEntryValueKeySC;
    static const BSFixedString ActiveEffectEntryDurationKeySC;
    static const BSFixedString ActiveEffectEntryActiveKeySC;
    static const BSFixedString ActiveEffectEntryCustomDescKeySC;
    static const BSFixedString ActiveEffectEntryShowPercentKeySC;
private:
    static const float UPDATE_THROTTLE_DELAY_MS;
    PipboyObject &rPlayerStatsObject;
    PipboyArray *pActiveEffectsArray;
    BSTHashMap<MagicItem *, PipboyObject *, BSTDefaultScatterTable> ActiveEffectsMap;
    BSTHashMap<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, PipboyObject *, BSTDefaultScatterTable> ActiveEffectEntriesMap;
};
