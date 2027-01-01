#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmessages.h"

HUDMessages::~HUDMessages() {
    BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *psource = &BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::QInstance();
    if (psource)
        psource->UnregisterSink(this);
}
