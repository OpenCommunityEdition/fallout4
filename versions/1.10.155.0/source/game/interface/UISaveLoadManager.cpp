#include "bsmain/xinisetting.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.h"

extern BGSSaveLoadManager *pSaveLoadManager;

SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);

bool UISaveLoadManager::PerformSaveValidityChecks(void (*apWinCallback)(), void (*apFailCallback)()) {
    if (apWinCallback)
        apWinCallback();
    return true;
}

UISaveLoadManager::UI_SAVE_DEVICE_ERROR UISaveLoadManager::CanSaveOnCurrentDevice() {
    return UISD_SUCCESS;
}

void UISaveLoadManager::SaveNewGame() {
    pSaveLoadManager->SaveGame(0, -1, 0, true);
}

void UISaveLoadManager::RemoveCharacterID(unsigned __int64 aID) {
    pSaveLoadManager->RemovePlayerID(aID);
}
