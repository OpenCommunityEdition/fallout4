#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.local.h"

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

bool SavefileMetadata::QModded() const {
    return Modded;
}

void BGSSaveLoadThread::Shutdown() {
    IsRunnning = false;
}

namespace LoadGameJob {

Data::Data(BGSSaveLoadManager &arManager, const char *apFileName, int aDeviceID, unsigned int aOutputStats, bool aCheckForMods, bool abIgnoreMissingContent) : rManager(arManager), pFileName(apFileName), DeviceID(aDeviceID), OutputStats(aOutputStats), _CheckForMods(aCheckForMods), bIgnoreMissingContent(abIgnoreMissingContent), bResult(false) {}

void Init() {}

}  // namespace LoadGameJob
