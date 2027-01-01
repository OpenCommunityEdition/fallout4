#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyvalue.h"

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
