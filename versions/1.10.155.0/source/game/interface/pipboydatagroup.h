#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bstevent.h"

class PipboyDataGroup;
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;

struct PipboyValueChangedEvent {
};

class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool) = 0;
protected:
    virtual void DoClearData() = 0;
    virtual void DoClearSink() = 0;
private:
    PipboyDataGroup(const PipboyDataGroup &);
public:
    PipboyDataGroup(PipboyThrottleManager & arThrottleManager, PipboyValue & arRootValue);
    void Clear();
    void LockDataGroup();
    void UnlockDataGroup();
    void DispatchChanges();
private:
    PipboyDataGroup & operator=(const PipboyDataGroup &);
protected:
    BSCriticalSection PipboyDataMutex;  // 0x60
    PipboyThrottleManager & rThrottleManager;  // 0x88
private:
    PipboyValue & rRootValue;  // 0x90
};
