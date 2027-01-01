#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/xgamesetting.h"

extern BGSSaveLoadManager *pSaveLoadManager;
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;
extern SettingT<GameSettingCollection> sSaveNotAvailable;

SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);

namespace {

BGSSaveLoadFileEntry *GetSaveGame(int aiSaveIndex) {
    return aiSaveIndex >= 0 && aiSaveIndex < static_cast<int>(pSaveLoadManager->GetSaveGameList().QSize()) ? pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - aiSaveIndex - 1] : nullptr;
}

}  // namespace

void UISaveLoadManager::ResetSaveList() {
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
}

bool UISaveLoadManager::PerformSaveValidityChecks(void (*apWinCallback)(), void (*apFailCallback)()) {
    if (apWinCallback)
        apWinCallback();
    return true;
}

UISaveLoadManager::UI_SAVE_DEVICE_ERROR UISaveLoadManager::CanSaveOnCurrentDevice() {
    return UISD_SUCCESS;
}

void UISaveLoadManager::SetSaveLoadListParams(const Scaleform::GFx::Value &arEntryList, unsigned char abyBatchSize) {
    SaveLoadEntryList = arEntryList;
    if (SaveLoadEntryList.IsArray()) {
        unsigned int uiValue = SaveLoadEntryList.GetArraySize();
        byBatchSize = abyBatchSize;
        if (!uiValue)
            bSaveLoadEntryListInitialized = static_cast<unsigned char>(uiValue);
    } else {
        byBatchSize = abyBatchSize;
    }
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

bool UISaveLoadManager::ContinueLastSavedGame() {
    bool bResult = false;
    if (pSaveLoadManager->GetSaveGameCount() > 0) {
        if (!pSaveLoadManager->QIsSaveGameListBuilt())
            pSaveLoadManager->BuildSaveGameList(pSaveLoadManager->QDisplayPlayerID());
        BGSSaveLoadFileEntry *psave = (&pSaveLoadManager->GetSaveGameList().GetFirst())[pSaveLoadManager->GetSaveGameList().QSize() - 1];
        if (!psave) {
            MessageMenuManager::QInstance().CreateOKMessage("", sSaveNotAvailable.String(), 0, WARN_SAVELOAD, false);
        } else if (psave->IsCorrupt() || psave->GetNeedsSync()) {
            MessageMenuManager::QInstance().CreateOKMessage("", sSaveGameCorruptMenuMessage.String(), 0, WARN_SAVELOAD, false);
        } else {
            QueueLoadGame(psave);
            bResult = true;
        }
    }
    return bResult;
}

void UISaveLoadManager::DeleteSave(int aiSaveIndex) {
    if (aiSaveIndex >= 0 && aiSaveIndex < static_cast<int>(pSaveLoadManager->GetSaveGameList().QSize()) &&
        pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - aiSaveIndex + -1]) {
        pSaveLoadManager->GetSaveGameList()[pSaveLoadManager->GetSaveGameList().QSize() - aiSaveIndex + -1]->DeleteGame();
        if (bLoadingSaves)
            --uiCurrIndex;
    }
}

bool UISaveLoadManager::ParseDateString(BGSSaveLoadFileEntry *apSaveEntry, BSStringT<char, -1,
    DynamicMemoryManagementPol> &arOutString) const {
    _FILETIME saveFileTime;
    apSaveEntry->GetSaveCreationFileTime(saveFileTime);
    if (!saveFileTime.dwHighDateTime && !saveFileTime.dwLowDateTime)
        return false;
    _FILETIME local;
    FileTimeToLocalFileTime(&saveFileTime, &local);
    _SYSTEMTIME LocalSysTime;
    FileTimeToSystemTime(&local, &LocalSysTime);
    arOutString.SPrintF("%u/%u/%d", static_cast<int>(LocalSysTime.wMonth), static_cast<int>(LocalSysTime.wDay), LocalSysTime.wYear % 100);
    return true;
}

void UISaveLoadManager::FillCharacterList(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arEntryList) {
    arEntryList.ClearElements();
    Scaleform::GFx::Value obj;
    double id = 0.0;
    arMovie.CreateObject(&obj);
    obj.SetMember("text", "$Show All Saves");
    obj.SetMember("id", id);
    arEntryList.PushBack(obj);

    pSaveLoadManager->FillPlayerIDNameMap();
    pSaveLoadManager->ForEachPlayerIDandName([&](unsigned __int64 aID, const BSFixedString &arName) -> BSContainer::ForEachResult {
        if (!arName.QEmpty()) {
            arMovie.CreateObject(&obj);
            obj.SetMember("text", arName.QString());
            id = static_cast<double>(aID);
            obj.SetMember("id", id);
            arEntryList.PushBack(obj);
        }
        return BSContainer::Continue;
    });
}

void UISaveLoadManager::RemoveCharacterID(unsigned __int64 aID) {
    pSaveLoadManager->RemovePlayerID(aID);
}

void UISaveLoadManager::SetCurrentCharacter(unsigned __int64 aCurrentID) {
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    pSaveLoadManager->ChangeDisplayPlayerID(aCurrentID);
    pSaveLoadManager->BuildSaveGameList(aCurrentID);
}
