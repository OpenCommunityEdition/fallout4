#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

// Events that anyone can send and hear: every type of event has one source, made at its first use.
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    // Sent at shutdown, to destroy the sources.
    struct KillSDMEvent {
    };

    class KillSDMEventSource : public BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
    };

    virtual ~BSTGlobalEvent() { EventSourceSDMKiller.Notify(KillSDMEvent()); }

    template <class Event>
    static void RegisterSink(BSTEventSink<Event> *apSink) {
        if (!EventSource<Event>::QInitialized())
            EventSource<Event>::InitSDM(&QInstance().EventSourceSDMKiller);
        EventSource<Event>::QInstance().RegisterSink(apSink);
    }

    template <class Event>
    static void UnregisterSink(BSTEventSink<Event> *apSink) {
        if (EventSource<Event>::QInitialized())
            EventSource<Event>::QInstance().UnregisterSink(apSink);
    }

    template <class Event>
    static void Notify(const Event &arEvent) {
        if (!EventSource<Event>::QInitialized())
            EventSource<Event>::InitSDM(&QInstance().EventSourceSDMKiller);
        EventSource<Event>::QInstance().Notify(arEvent);
    }

    template <class Event>
    class EventSource : public BSTSingletonSDM<EventSource<Event>, ::BSTSingletonSDMOpStaticBuffer>,
                        public BSTEventSink<BSTGlobalEvent::KillSDMEvent>,
                        public BSTEventSource<Event> {
    public:
        EventSource(BSTGlobalEvent::KillSDMEventSource *apEventSourceSDMKiller) { mustDeref(apEventSourceSDMKiller).RegisterSink(this); }

        virtual BSEventNotifyControl ProcessEvent(const BSTGlobalEvent::KillSDMEvent &arEvent,
                                                  BSTEventSource<BSTGlobalEvent::KillSDMEvent> *apEventSource) {
            mustDeref(apEventSource).UnregisterSink(this);
            EventSource<Event>::KillSDM();
            return Continue;
        }
    };

private:
    BSTGlobalEvent::KillSDMEventSource EventSourceSDMKiller;
};
