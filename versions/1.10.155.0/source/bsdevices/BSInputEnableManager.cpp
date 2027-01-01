#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsdevices/bsinputenablemanager.h"

void BSInputEnableManager::ForceUserEventEnabled(unsigned int auiUserEventFlags, bool abEnable) {
    BSAutoLock<BSSpinLock> autoLock(kCacheLock);
    if (abEnable)
        uiForceEnableInputUserEventsFlags |= auiUserEventFlags;
    else
        uiForceEnableInputUserEventsFlags &= ~auiUserEventFlags;
}

void BSInputEnableManager::ForceOtherEventEnabled(unsigned int auiOtherEventFlags, bool abEnable) {
    BSAutoLock<BSSpinLock> autoLock(kCacheLock);
    if (abEnable)
        uiForceOtherInputEventsFlags |= auiOtherEventFlags;
    else
        uiForceOtherInputEventsFlags &= ~auiOtherEventFlags;
}

void BSInputEnableManager::ClearForcedState() {
    BSAutoLock<BSSpinLock> autoLock(kCacheLock);
    uiForceEnableInputUserEventsFlags = 0;
    uiForceOtherInputEventsFlags = 0;
}

void BSInputEnableManager::StartSaveLoad() {
    BSAutoLock<BSSpinLock> autoLock(kLayerLock);
    IsCurrentlyInSaveLoad = true;
}

void BSInputEnableManager::EndSaveLoad() {
    BSAutoLock<BSSpinLock> autoLock(kLayerLock);
    IsCurrentlyInSaveLoad = false;
}
