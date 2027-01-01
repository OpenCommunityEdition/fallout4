#pragma once
#include "bscore/bstevent.h"
#include "game/interface/pipboydatagroup.h"
#include "shared/misc/bipedanimdef.h"

class BSFixedString;
class MenuOpenCloseEvent;
class PipboyArray;
class PipboyObject;
class PipboyStatusData;
class PipboyThrottleManager;
class TESBoundObject;
class UserEventEnabledEvent;
template <class T> class BSTEventSource;
namespace BGSInventoryListEvent { struct Event; }
namespace LoadingStatusChanged { struct Event; }
namespace PlayerInDialogueChanged { struct Event; }
namespace PlayerLifeStateChanged { struct Event; }
namespace VATSEvents { struct ModeChange; }

class PipboyStatusData : public PipboyDataGroup, public BSTEventSink<PlayerLifeStateChanged::Event>,
        public BSTEventSink<PlayerInDialogueChanged::Event>, public BSTEventSink<MenuOpenCloseEvent>,
        public BSTEventSink<BGSInventoryListEvent::Event>, public BSTEventSink<LoadingStatusChanged::Event>,
        public BSTEventSink<VATSEvents::ModeChange>, public BSTEventSink<UserEventEnabledEvent> {
    PipboyStatusData(const PipboyStatusData &);
public:
    PipboyStatusData(PipboyThrottleManager &arThrottleManager, PipboyObject &arStatusObject);
    virtual void Populate(bool abNewGame);
    virtual void DoClearData();
    virtual void DoClearSink();
    void Update();
    bool IsDataAvailable() const;
    bool IsReadOnly() const;
protected:
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent &arEvent, BSTEventSource<UserEventEnabledEvent> *apSrc);
    virtual BSEventNotifyControl ProcessEvent(const VATSEvents::ModeChange &arEvent, BSTEventSource<VATSEvents::ModeChange> *apSrc);
    virtual BSEventNotifyControl ProcessEvent(const LoadingStatusChanged::Event &arEvent,
                                              BSTEventSource<LoadingStatusChanged::Event> *apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event &arEvent,
                                              BSTEventSource<BGSInventoryListEvent::Event> *apSrc);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *apSrc);
    virtual BSEventNotifyControl ProcessEvent(const PlayerInDialogueChanged::Event &arEvent,
                                              BSTEventSource<PlayerInDialogueChanged::Event> *apSrc);
    virtual BSEventNotifyControl ProcessEvent(const PlayerLifeStateChanged::Event &arEvent,
                                              BSTEventSource<PlayerLifeStateChanged::Event> *apSrc);
private:
    void UpdateMenuOpened();
    void UpdatePipboyNotEquipped();
    void UpdateInVatsPlayback();
    bool IsObjectPipboy(const TESBoundObject *arObject, BIPED_OBJECT pipboyObject) const;
    bool IsObjectPipboy(const TESBoundObject *arObject) const;
    bool IsInAnimation() const;
    void AddMinigameFormId(PipboyArray &arFormIdArray, unsigned int aMinigameFormId);
    PipboyStatusData & operator=(const PipboyStatusData &);
    static const BSFixedString IsDataUnavailableKeySC;
    static const BSFixedString IsPlayerDeadKeySC;
    static const BSFixedString IsLoadingKeySC;
    static const BSFixedString IsPlayerInDialogueKeySC;
    static const BSFixedString IsMenuOpenKeySC;
    static const BSFixedString IsPipboyNotEquippedKeySC;
    static const BSFixedString IsInVatsKeySC;
    static const BSFixedString IsInVatsPlaybackKeySC;
    static const BSFixedString IsInAnimationKeySC;
    static const BSFixedString IsInAutoVanityKeySC;
    static const BSFixedString IsPlayerMovementLockedSC;
    static const BSFixedString IsPlayerPipboyLockedSC;
    static const BSFixedString PipboyEffectColorKeySC;
    static const BSFixedString MinigameFormIdArrayKeySC;
    PipboyObject &rStatusObject;
    PipboyArray *pPipboyEffectColorArray;
};
