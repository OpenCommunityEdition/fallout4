#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsdevices/bsinputenablemanager.h"

#undef BS_FILE
#define BS_FILE "BSInputEnableManager.cpp"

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
    BSASSERT(324, !IsCurrentlyInSaveLoad, "Mismatched input enable manager save/load start and end");
    IsCurrentlyInSaveLoad = true;
}

void BSInputEnableManager::EndSaveLoad() {
    BSAutoLock<BSSpinLock> autoLock(kLayerLock);
    BSASSERT(332, IsCurrentlyInSaveLoad, "Mismatched input enable manager save/load start and end");
    IsCurrentlyInSaveLoad = false;
}
