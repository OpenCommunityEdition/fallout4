#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

namespace BSCoreMessage { class MessageSource; struct Event; }

namespace BSCoreMessage {

class MessageSource : public BSTEventSource<BSCoreMessage::Event>, public BSTSingletonImplicit<BSCoreMessage::MessageSource> {
public:
    MessageSource();
};

}  // namespace BSCoreMessage
