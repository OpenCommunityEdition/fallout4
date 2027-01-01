#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"

class BSFixedString;
class CanDisplayNextHUDMessage;
class HUDMessageDisplayDataEvent;
class HUDQuestVaultBoySwfName;
class HasHUDMessagesEvent;
class ShowingFeaturedItemVaultBoyEvent;
struct BSTObjectArenaHeapAlloc;
struct ClearHUDMessagesEvent;
struct HUDInventoryChangeMessageEvent;
struct HUDModeEvent;
struct ShowHUDMessageEvent;
struct ThrottleMessageData;
template <class T> class BSTEventSource;

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>, public BSTEventSink<ShowHUDMessageEvent>, public BSTEventSink<ClearHUDMessagesEvent>, public BSTEventSink<HUDModeEvent> {
public:
    typedef BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> MessageThrottleArena;
    typedef BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> MessageQueueArena;
    HUDMessagesModel();
    virtual ~HUDMessagesModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ClearHUDMessagesEvent &, BSTEventSource<ClearHUDMessagesEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ShowHUDMessageEvent &, BSTEventSource<ShowHUDMessageEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HUDInventoryChangeMessageEvent &, BSTEventSource<HUDInventoryChangeMessageEvent> *);
    bool IsThrottled(const BSFixedString & arMessageText) const;
    static const unsigned int ThrottleArrayBaseSizeSC;
    static const unsigned int ExpectedNumQueuedMessagesSC;
    BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;  // 0x20
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;  // 0x50
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;  // 0x68
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;  // 0x90
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;  // 0xa8
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;  // 0xc0
    BSSpinLock ThrottleArenaLock;  // 0xf8
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;  // 0x100
    BSSpinLock QueuedMessagesLock;  // 0x138
    HUDModes MessagesHUDModes;  // 0x140
};
