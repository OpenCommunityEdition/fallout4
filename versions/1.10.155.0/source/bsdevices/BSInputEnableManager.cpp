#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "BSInputEnableManager.cpp"

void BSInputEnableManager::RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *apSink) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 85);
    BSTEventSource<UserEventEnabledEvent>::RegisterSink(apSink);
}

void BSInputEnableManager::UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *apSink) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 93);
    BSTEventSource<UserEventEnabledEvent>::UnregisterSink(apSink);
}

void BSInputEnableManager::RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent> *apSink) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 101);
    BSTEventSource<OtherEventEnabledEvent>::RegisterSink(apSink);
}

void BSInputEnableManager::UnregisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent> *apSink) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 109);
    BSTEventSource<OtherEventEnabledEvent>::UnregisterSink(apSink);
}

void BSInputEnableManager::RegisterForLayerDestroyed(BSTEventSink<InputEnableLayerDestroyedEvent> *apSink) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 117);
    BSTEventSource<InputEnableLayerDestroyedEvent>::RegisterSink(apSink);
}

void BSInputEnableManager::UnregisterForLayerDestroyed(BSTEventSink<InputEnableLayerDestroyedEvent> *apSink) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 125);
    BSTEventSource<InputEnableLayerDestroyedEvent>::UnregisterSink(apSink);
}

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

void BSInputEnableManager::UpdateCachedResults() {
    uiCachedInputUserEventsFlags = 0xFFFFFFFF;
    uiCachedOtherInputEventsFlags = 0xFFFFFFFF;
    for (unsigned int uicurLayer = 0; uicurLayer < kLayers.QSize(); ++uicurLayer) {
        if (kLayerWrappers[uicurLayer]->QInUse())
            kLayers[uicurLayer].MergeWithFlags(uiCachedInputUserEventsFlags, uiCachedOtherInputEventsFlags);
    }
}
