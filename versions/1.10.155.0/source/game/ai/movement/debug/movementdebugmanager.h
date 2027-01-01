#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class MovementDebugManager;
class MovementDebugManagerImpl;
struct DebugOverlayUpdateEvent;

class MovementDebugManager : public BSTSingletonSDM<MovementDebugManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<DebugOverlayUpdateEvent> {
public:
    MovementDebugManager();
    virtual ~MovementDebugManager();
private:
    virtual BSEventNotifyControl ProcessEvent(const DebugOverlayUpdateEvent &, BSTEventSource<DebugOverlayUpdateEvent> *);
    MovementDebugManagerImpl *pImpl;
};
