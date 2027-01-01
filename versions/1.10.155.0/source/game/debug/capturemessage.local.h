#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bstevent.h"

namespace CaptureMessage {

class Sink : public BSTEventSink<BSCoreMessage::Event> {
public:
    Sink();
    void On(bool abTF);
    bool QOn() const;
private:
    void SendMessageA(const char *, const char *);
    virtual BSEventNotifyControl ProcessEvent(const BSCoreMessage::Event &arEvent, BSTEventSource<BSCoreMessage::Event> *);
    bool bOn;
};

}  // namespace CaptureMessage
