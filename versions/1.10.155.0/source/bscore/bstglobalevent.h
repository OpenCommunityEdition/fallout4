#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BSTGlobalEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    struct KillSDMEvent {
    };
    class KillSDMEventSource : public BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
    };
    template <class T>
    class EventSource : public BSTSingletonSDM<BSTGlobalEvent::EventSource<T>, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<BSTGlobalEvent::KillSDMEvent>, public BSTEventSource<T> {
    public:
        EventSource(BSTGlobalEvent::KillSDMEventSource * apEventSourceSDMKiller);
        virtual BSEventNotifyControl ProcessEvent(const BSTGlobalEvent::KillSDMEvent & arEvent, BSTEventSource<BSTGlobalEvent::KillSDMEvent> * apEventSource);
    };
    virtual ~BSTGlobalEvent();
private:
    BSTGlobalEvent::KillSDMEventSource EventSourceSDMKiller;  // 0x10
};
