#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxobject.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"

class CanDisplayNextHUDMessage;
class HUDMessageDisplayDataEvent;
class HUDQuestVaultBoySwfName;
class HasHUDMessagesEvent;
class ShowingFeaturedItemVaultBoyEvent;
struct ClearHUDMessagesEvent;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Value; }}

class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
    HUDMessages(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDMessages();
private:
    virtual void UpdateDisplayObject();
    virtual BSEventNotifyControl ProcessEvent(const ClearHUDMessagesEvent &, BSTEventSource<ClearHUDMessagesEvent> *);
    void AddQueuedMessage();
    BSGFxObject MessageArray;  // 0x100
    BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;  // 0x138
    BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;  // 0x150
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;  // 0x168
    BSTValueEventSink<HUDMessageDisplayDataEvent> NextMessageData;  // 0x190
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;  // 0x1c8
};
