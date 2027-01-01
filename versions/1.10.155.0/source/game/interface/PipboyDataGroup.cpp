#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboythrottlemanager.h"
#include "game/interface/pipboyvalue.h"

PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager &arThrottleManager,
    PipboyValue &arRootValue) : rThrottleManager(arThrottleManager), rRootValue(arRootValue) {
}

void PipboyDataGroup::LockDataGroup() {
    PipboyDataMutex.Lock();
}

void PipboyDataGroup::UnlockDataGroup() {
    PipboyDataMutex.Unlock();
}

void PipboyDataGroup::Clear() {
    DoClearSink();
    PipboyDataMutex.Lock();
    DoClearData();
    PipboyDataMutex.Unlock();
}

void PipboyDataGroup::DispatchChanges() {
    if (rRootValue.QIsDirtyToGame())
        Notify(PipboyValueChangedEvent());
}
