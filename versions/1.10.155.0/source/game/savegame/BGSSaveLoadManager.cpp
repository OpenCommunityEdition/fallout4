#include <windows.h>
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/mainmenu.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadheader.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.local.h"

extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QPauseMenu(); }
namespace InterfaceStrings { const BSFixedString &QPauseMenuBackOutFromLoadGame(); }
namespace InterfaceStrings { const BSFixedString &QRefreshMenu(); }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }
extern BGSSaveLoadManager::QUEUED_TASK LoadGameMissingContentType;
extern BGSSaveLoadManager *pSaveLoadManager;
namespace { void RevertUIFromBadSave(); }
namespace LoadGameJob { bool Run(BGSSaveLoadManager &, const char *, int, unsigned int, bool, bool); }

SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
SettingT<INISettingCollection> bOutputSaveGameScreenshot("bOutputSaveGameScreenshot:SaveGame", false);
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);

SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame",
    "This save game was created on a later version of Fallout 4. Please download any updates.");

SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);

namespace {

void SetPlayerIDSaveFlag(unsigned __int64 &arID, unsigned int aFlag, bool abVal) {
    if (abVal)
        arID |= static_cast<unsigned __int64>(aFlag) << 32;
    else
        arID &= ~(static_cast<unsigned __int64>(aFlag) << 32);
}

BSEventNotifyControl PlayerIDUpdater::ProcessEvent(const PlayerDifficultySettingChanged::Event &arEvent,
                                                   BSTEventSource<PlayerDifficultySettingChanged::Event> *apTEventSource) {
    if (!MainMenu::QLoadFromMainMenu())
        pSaveLoadManager->UpdateCurrentPlayerID(true);
    return Continue;
}

}  // namespace

bool SavefileMetadata::QModded() const {
    return Modded;
}

void BGSSaveLoadThread::Shutdown() {
    IsRunnning = false;
}

void BGSSaveLoadManager::Destroy() {
    delete pSaveLoadManager;
    pSaveLoadManager = 0;
}

bool BGSSaveLoadManager::SaveGameOnDisk(BGSSaveLoadFile *apfile, bool abAutoSave) {
    if (apfile != pSaveLoadFile)
        CloseSaveFile(apfile, true);
    return true;
}

namespace {

void RevertUIFromBadSave() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    bool bMenuOpen = UI::QInstance().GetMenuOpen(InterfaceStrings::QPauseMenu());
    const BSFixedString *pFixedString;
    const BSFixedString *pFixedString2;
    if (bMenuOpen) {
        const BSFixedString &kPauseMenuBackOutFromLoadGame = InterfaceStrings::QPauseMenuBackOutFromLoadGame();
        pFixedString = &InterfaceStrings::QPauseMenu();
        pFixedString2 = &kPauseMenuBackOutFromLoadGame;
    } else {
        const BSFixedString &kRefreshMenu = InterfaceStrings::QRefreshMenu();
        pFixedString = &InterfaceStrings::QMainMenu();
        pFixedString2 = &kRefreshMenu;
    }
    BSUIMessageData::SendUIStringBoolMessage(*pFixedString, UIMT_UPDATE, *pFixedString2, true);
}

void LoadGameMissingContentCallBack::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pSaveLoadManager->QueueSaveLoadTask(LoadGameMissingContentType);
    else if (acButtonPressed == 1)
        RevertUIFromBadSave();
}

void ObsoleteSaveCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        RevertUIFromBadSave();
}

}  // namespace

namespace LoadGameJob {

Data::Data(BGSSaveLoadManager &arManager, const char *apFileName, int aDeviceID, unsigned int aOutputStats, bool aCheckForMods,
           bool abIgnoreMissingContent) : rManager(arManager), pFileName(apFileName), DeviceID(aDeviceID), OutputStats(aOutputStats),
           _CheckForMods(aCheckForMods), bIgnoreMissingContent(abIgnoreMissingContent), bResult(false) {}

void Data::LoadGame() {
    bResult = rManager.DoLoadGame(pFileName, DeviceID, OutputStats, _CheckForMods, bIgnoreMissingContent);
}

void Init() {}

}  // namespace LoadGameJob

bool BGSSaveLoadManager::LoadGame(const char *apFileName, int aiDeviceID, unsigned int auiOutputStats, bool aCheckForMods,
                                  bool abIgnoreMissingContent) {
    return LoadGameJob::Run(*this, apFileName, aiDeviceID, auiOutputStats, aCheckForMods, abIgnoreMissingContent);
}

void BGSSaveLoadManager::ForceSave() {
    SaveGame(0, -1, 0, true);
}

void BGSSaveLoadManager::CheckAvailableDiskSpace() {
    BSSaveDataSystemUtility::QInstance().WarnMinimumDiskSpaceNotMet();
}

bool BGSSaveLoadManager::CanSave(int aiDeviceID) const {
    return true;
}

int BGSSaveLoadManager::GetMajorVersion() {
    return BGSSaveLoadHeader::CURRENT_MAJOR_VERSION;
}

unsigned char BGSSaveLoadManager::GetMinorVersion() {
    return BGSSaveLoadHeader::CURRENT_MINOR_VERSION;
}

bool BGSSaveLoadManager::IsSaveFileNameGenerated(const char *apSaveFileName) {
    return apSaveFileName && _strnicmp(apSaveFileName, "Save", 4) == 0;
}

bool BGSSaveLoadManager::IsSaveFileNameAutosave(const char *apSaveFileName) {
    return apSaveFileName && _strnicmp(apSaveFileName, "Autosave", 8) == 0;
}

bool BGSSaveLoadManager::IsSaveFileNameExitsave(const char *apSaveFileName) {
    return apSaveFileName && _strnicmp(apSaveFileName, "Exitsave", 8) == 0;
}

bool BGSSaveLoadManager::IsSaveFileNameQuicksave(const char *apSaveFileName) {
    return apSaveFileName && _strnicmp(apSaveFileName, "Quicksave", 9) == 0;
}

bool BGSSaveLoadManager::IsSaveFileNameCustom(const char *apSaveFileName) const {
    return !apSaveFileName || (_strnicmp(apSaveFileName, "Save", 4) != 0 && _strnicmp(apSaveFileName, "Autosave", 8) != 0 &&
        _strnicmp(apSaveFileName, "Quicksave", 9) != 0 && _strnicmp(apSaveFileName, "Exitsave", 8) != 0);
}

void BGSSaveLoadManager::SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT aeRESULT) {
    pSaveLoadManager->bHasSaveData = BSSaveDataSystemUtility::QInstance().GetSaveDataEntries("-SAVE-", 0, 0) != 0;
}
