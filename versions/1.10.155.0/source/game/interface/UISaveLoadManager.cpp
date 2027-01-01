#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"

extern BGSSaveLoadManager *pSaveLoadManager;

SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);

namespace {

BGSSaveLoadFileEntry *GetSaveGame(int aiSaveIndex) {
    if (aiSaveIndex >= 0 && aiSaveIndex < static_cast<int>(pSaveLoadManager->GetSaveGameList().QSize()))
        return pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - aiSaveIndex + -1];
    return 0;
}

}  // namespace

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

void UISaveLoadManager::OverwriteSave(unsigned int auiSaveIndex) {
    if (static_cast<int>(auiSaveIndex) >= 0 &&
        static_cast<int>(auiSaveIndex) < static_cast<int>(pSaveLoadManager->GetSaveGameList().QSize()) &&
        pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - auiSaveIndex + -1])
        pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - auiSaveIndex + -1]->SaveGame();
}

void UISaveLoadManager::DeleteSave(int aiSaveIndex) {
    if (aiSaveIndex >= 0 && aiSaveIndex < static_cast<int>(pSaveLoadManager->GetSaveGameList().QSize()) &&
        pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - aiSaveIndex + -1]) {
        pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - aiSaveIndex + -1]->DeleteGame();
        if (bLoadingSaves)
            --uiCurrIndex;
    }
}

void UISaveLoadManager::RemoveCharacterID(unsigned __int64 aID) {
    pSaveLoadManager->RemovePlayerID(aID);
}
