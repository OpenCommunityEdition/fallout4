#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmessages.h"
#include "game/interface/hud/hudmodes.h"

HUDMessages::HUDMessages(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QMessagesModesA()), MessageArray(GetMember("MessageArray")) {
    BSTGlobalEvent::RegisterSink<ClearHUDMessagesEvent>(this);
    DisableWidgetDisplay();
}

HUDMessages::~HUDMessages() {
    BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *psource = &BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::QInstance();
    if (psource)
        psource->UnregisterSink(this);
}
