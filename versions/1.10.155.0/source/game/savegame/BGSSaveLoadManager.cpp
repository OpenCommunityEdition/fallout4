#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bseventflags.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/pipboymanager.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadheader.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/xgamesetting.h"

#undef BS_FILE
#define BS_FILE "SaveGame\\BGSSaveLoadManager.cpp"
namespace { extern unsigned int ModdedSaveFlag; }
namespace { extern unsigned int SurvivalSaveFlag; }
extern SettingT<GameSettingCollection> sModdedString;
extern SettingT<GameSettingCollection> sSurvivalString;
extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QPauseMenu(); }
namespace InterfaceStrings { const BSFixedString &QPauseMenuBackOutFromLoadGame(); }
namespace InterfaceStrings { const BSFixedString &QRefreshMenu(); }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }
extern BGSSaveLoadManager::QUEUED_TASK LoadGameMissingContentType;
extern BGSSaveLoadManager *pSaveLoadManager;
namespace { void RevertUIFromBadSave(); }
namespace LoadGameJob { bool Run(BGSSaveLoadManager &, const char *, int, unsigned int, bool, bool); }
extern SettingT<INISettingCollection> sLocalSavePath;
extern NiPointer<PlayerCharacter> pPlayer;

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

unsigned __int64 TranslateFileIDToPlayerID(const char *apFileID) {
    unsigned __int64 playerID = 0;
    if (apFileID && *apFileID) {
        char *pend = 0;
        playerID = BSstrtoul(apFileID, &pend, 16);
        if (pend - apFileID != 8) {
            playerID = 0;
        } else if (pend) {
            if (*pend == 'S') {
                playerID |= static_cast<unsigned __int64>(SurvivalSaveFlag) << 32;
                ++pend;
            }
            if (*pend == 'M')
                playerID |= static_cast<unsigned __int64>(ModdedSaveFlag) << 32;
        }
    }
    return playerID;
}

void TranslatePlayerIDToPlayerNameSuffix(unsigned __int64 aPlayerID, BSFixedString &arNameSuffix) {
    arNameSuffix = BSFixedString::QEmptyString();
    unsigned __int64 highFlags = aPlayerID >> 32;
    if (!highFlags)
        return;
    char ptemp[260];
    memset(ptemp, 0, 260);
    BSstrcat(ptemp, 260, " [");
    bool badded = false;
    if (highFlags & ModdedSaveFlag) {
        BSstrcat(ptemp, 260, sModdedString.uValue.str);
        badded = true;
    }
    if (highFlags & SurvivalSaveFlag) {
        if (badded)
            BSstrcat(ptemp, 260, " ");
        BSstrcat(ptemp, 260, sSurvivalString.uValue.str);
    }
    BSstrcat(ptemp, 260, "]");
    arNameSuffix << ptemp;
}

BSEventNotifyControl PlayerIDUpdater::ProcessEvent(const PlayerDifficultySettingChanged::Event &arEvent,
                                                   BSTEventSource<PlayerDifficultySettingChanged::Event> *apTEventSource) {
    if (!MainMenu::QLoadFromMainMenu())
        pSaveLoadManager->UpdateCurrentPlayerID(true);
    return Continue;
}

}  // namespace

SavefileMetadata::SavefileMetadata() : PlayerLevel(0), FilenameVersion(0), SaveGameNumber(0), PlayerID(0), IsValid(false),
    HasSaveNumber(false), NeedsSync(false), Modded(false), Survival(false) {
    BSmemset(this, 0, 260);
}

unsigned int SavefileMetadata::GetSaveNumber() const {
    if (HasSaveNumber)
        return SaveGameNumber;
    int index = 1;
    if (!BSstrnicmp(FileNameA, "Autosave", 8)) {
        index = atoi(&FileNameA[8]);
    } else if (!BSstrnicmp(FileNameA, "Save", 4))
        index = atoi(&FileNameA[4]);
    return index;
}

bool SavefileMetadata::QModded() const {
    return Modded;
}

void BGSSaveLoadThread::RequestTask(const BGSSaveLoadThread::AsyncRequest &aRequest) {
    do {
    } while (!AsyncSaveLoadOperationQueue.Push(aRequest));
    HaveTask.Signal();
}

void BGSSaveLoadThread::Shutdown() {
    IsRunnning = false;
}

void BGSSaveLoadManager::Destroy() {
    delete pSaveLoadManager;
    pSaveLoadManager = 0;
}

void BGSSaveLoadManager::GetFullFileName(const char *apFileName, char *apFullFileName) {
    BSstrcpy(apFullFileName, 260, apFileName);
    unsigned __int64 ilength = BSstrlen(apFullFileName);
    if (ilength < 4 || BSstricmp(&apFullFileName[ilength - 4], ".fos"))
        BSstrcat(apFullFileName, 260, ".fos");
}

void BGSSaveLoadManager::GetSaveDirectoryPath(char *apDirectoryPath) {
    strcpy_s(apDirectoryPath, 260, BSUtilities::GetPersonalPath());
    strcat_s(apDirectoryPath, 260, sLocalSavePath.String());
    CreateDirectoryA(apDirectoryPath, 0);
}

bool BGSSaveLoadManager::SaveGameOnDisk(BGSSaveLoadFile *apfile, bool abAutoSave) {
    if (apfile != pSaveLoadFile)
        CloseSaveFile(apfile, true);
    return true;
}

namespace {

void RevertUIFromBadSave() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 1441);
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

void JobFn(void *apData) {
    static_cast<Data *>(apData)->bResult = static_cast<Data *>(apData)->rManager.DoLoadGame(static_cast<Data *>(apData)->pFileName, static_cast<Data *>(apData)->DeviceID, static_cast<Data *>(apData)->OutputStats, static_cast<Data *>(apData)->_CheckForMods, static_cast<Data *>(apData)->bIgnoreMissingContent);
}

void Init() {}

}  // namespace LoadGameJob

bool BGSSaveLoadManager::LoadGame(const char *apFileName, int aiDeviceID, unsigned int auiOutputStats, bool aCheckForMods,
                                  bool abIgnoreMissingContent) {
    BSASSERT(1586, apFileName && *apFileName != 0, "BGSSaveLoadManager::LoadGame -- Empty filename!");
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

bool BGSSaveLoadManager::IsLoadingAllowed() const {
    bool bresult = true;
    if (!BSInputEnableManager::QInstance().UserEventEnabled(8))
        return false;
    if (PipboyManager::QInstance().QPipboyAnimating())
        return false;
    if (SaveOperationDelayCounter)
        bresult = false;
    return bresult;
}

int BGSSaveLoadManager::GetMajorVersion() {
    return BGSSaveLoadHeader::CURRENT_MAJOR_VERSION;
}

unsigned char BGSSaveLoadManager::GetMinorVersion() {
    return BGSSaveLoadHeader::CURRENT_MINOR_VERSION;
}

void BGSSaveLoadManager::GetVersionInfo(char *apVersionInfo, unsigned int aiSize) {
    char puserName[260];
    char pdateString[260];
    _SYSTEMTIME localTime;
    puserName[0] = '\0';
    memset(&puserName[1], 0, 259);
    pdateString[0] = '\0';
    memset(&pdateString[1], 0, 259);
    unsigned long ilength = 260;
    GetUserNameA(puserName, &ilength);
    GetLocalTime(&localTime);
    BSsprintf(pdateString, 260, "%u/%u/%02u %02u:%02u:%02u", static_cast<int>(localTime.wMonth), static_cast<int>(localTime.wDay),
        static_cast<int>(localTime.wYear), static_cast<int>(localTime.wHour), static_cast<int>(localTime.wMinute),
        static_cast<int>(localTime.wSecond));
    BSsprintf(apVersionInfo, aiSize, "%s - %s, EXE Version: %s, Save Version %i.%u", puserName, pdateString, "1.10.155.0",
        BGSSaveLoadHeader::CURRENT_MAJOR_VERSION, static_cast<int>(BGSSaveLoadHeader::CURRENT_MINOR_VERSION));
}

void BGSSaveLoadManager::SetMostRecentSaveGame(const char *apSaveFileName, int aiDeviceID) {
    AutoMemContext tempMemContext(MC_GAME_SAVELOAD, true, BS_FILE, 2886);
    if (apSaveFileName) {
        char *pOldName = pMostRecentSaveGame;
        if (pOldName == apSaveFileName)
            return;
        delete[] pOldName;
        unsigned __int64 ilength = BSstrlen(apSaveFileName) + 1;
        pMostRecentSaveGame = new char[ilength];
        BSstrcpy(pMostRecentSaveGame, ilength, apSaveFileName);
        iMostRecentSaveGameDeviceID = aiDeviceID;
    }
}

bool BGSSaveLoadManager::LoadMostRecentSaveGame() {
    char *pMostRecentSaveGame2 = pMostRecentSaveGame;
    if (!pMostRecentSaveGame2)
        return false;
    int iMostRecentSaveGameDeviceID2 = iMostRecentSaveGameDeviceID;
    BSASSERT(1586, *pMostRecentSaveGame2 != 0, "BGSSaveLoadManager::LoadGame -- Empty filename!");
    return LoadGameJob::Run(*this, pMostRecentSaveGame2, iMostRecentSaveGameDeviceID2, 0, true, false);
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

bool BGSSaveLoadManager::IsSaveFileNameModded(const char *apSaveFileName) {
    if (apSaveFileName) {
        SavefileMetadata nameParser;
        nameParser.FillDataFromFileName(apSaveFileName);
        return nameParser.Modded;
    }
    return false;
}

bool BGSSaveLoadManager::IsSaveFileNameCustom(const char *apSaveFileName) const {
    return !apSaveFileName || (_strnicmp(apSaveFileName, "Save", 4) != 0 && _strnicmp(apSaveFileName, "Autosave", 8) != 0 &&
        _strnicmp(apSaveFileName, "Quicksave", 9) != 0 && _strnicmp(apSaveFileName, "Exitsave", 8) != 0);
}

void BGSSaveLoadManager::GetPlayerLocationName(char *apLocationName) const {
    strcpy_s(apLocationName, 260, pPlayer->GetMapNameForLocation().QString());
}

void BGSSaveLoadManager::CleanUpSaveLoadFile() {
    BGSSaveLoadFile *oldCache = pSaveLoadFile;
    if (oldCache) {
        delete oldCache;
        pSaveLoadFile = 0;
    }
}

void BGSSaveLoadManager::SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT aeRESULT) {
    pSaveLoadManager->bHasSaveData = BSSaveDataSystemUtility::QInstance().GetSaveDataEntries("-SAVE-", 0, 0) != 0;
}

void BGSSaveLoadManager::UpdateCurrentPlayerID(bool abRebuildList) {
    unsigned __int64 id = CurrentPlayerID;
    if (!id)
        return;
    if (TESDataHandler::QInstance().CheckModsLoaded(true))
        id |= static_cast<unsigned __int64>(ModdedSaveFlag) << 32;
    else
        id &= ~(static_cast<unsigned __int64>(ModdedSaveFlag) << 32);
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        id |= static_cast<unsigned __int64>(SurvivalSaveFlag) << 32;
    else
        id &= ~(static_cast<unsigned __int64>(SurvivalSaveFlag) << 32);
    if (id != CurrentPlayerID) {
        CurrentPlayerID = id;
        if (SaveGameListBuildID != id) {
            iCurrentSaveGameNumber = 0;
            uiCurrentAutoSaveNumber = 0;
        }
        if (id != DisplayPlayerID) {
            DisplayPlayerID = id;
            BSSaveDataSystemUtility::QInstance().SetFilterPlayerID(id);
        }
        if (abRebuildList)
            BuildSaveGameList(id);
    }
}
