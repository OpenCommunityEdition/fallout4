#pragma once
#include "bscore/bstevent.h"

template <class T> class BSTEventSource;
namespace BSCoreMessage { struct Event; }

namespace BGSGameWarningsHandler {

class GameWarningsSink : public BSTEventSink<BSCoreMessage::Event> {
    virtual BSEventNotifyControl ProcessEvent(const BSCoreMessage::Event &, BSTEventSource<BSCoreMessage::Event> *);
};

}  // namespace BGSGameWarningsHandler
