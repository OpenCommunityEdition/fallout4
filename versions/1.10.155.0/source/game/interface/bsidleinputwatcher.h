#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"

class BSIdleInputWatcher;
class InputEvent;
class MenuOpenCloseEvent;
struct IdleInputEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

struct IdleInputEvent {
    IdleInputEvent(bool abFlag);
    bool bStarting;  // 0x0
};

class BSIdleInputWatcher : public BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSource<IdleInputEvent> {
public:
    BSIdleInputWatcher();
    virtual ~BSIdleInputWatcher();
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void ResetInputTime();
private:
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    bool ShouldCheckForIdleness() const;
    unsigned __int64 uiLastInputTime;  // 0x78
    unsigned char byDisableCount;  // 0x80
    bool bIsInputIdle;  // 0x81
};
