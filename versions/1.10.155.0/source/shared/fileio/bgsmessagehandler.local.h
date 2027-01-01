#pragma once
#include "bscore/bstevent.h"

namespace BSCoreMessage { struct Event; }

namespace BGSMessageHandler {

class MessageFileSink : public BSTEventSink<BSCoreMessage::Event> {
    virtual BSEventNotifyControl ProcessEvent(const BSCoreMessage::Event &, BSTEventSource<BSCoreMessage::Event> *);
};

}  // namespace BGSMessageHandler
