#include <windows.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfile.h"
#include "game/savegame/bgssaveloaddefines.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

extern BGSSaveLoadManager *pSaveLoadManager;
#undef BS_FILE
#define BS_FILE "SaveGame\\BGSSaveLoadFile.cpp"

BGSSaveLoadFile::~BGSSaveLoadFile() {
    delete pFile;
}

bool BGSSaveLoadFile::Open() {
    if (pSaveLoadManager->GetSimulatedMode())
        return true;
    return pFile->Open(false, false);
}

unsigned int BGSSaveLoadFile::GetFileSize() {
    if (pSaveLoadManager->GetSimulatedMode())
        return iSimulatedFileSize;
    return static_cast<unsigned int>(pFile->GetFileSize());
}

void BGSSaveLoadFile::SeekSet(int aiPosition) {
    if (pSaveLoadManager->GetSimulatedMode())
        iSimulatedFilePosition = aiPosition;
    else
        pFile->Seek(aiPosition, NiFile::ms_iSeekSet);
}

void BGSSaveLoadFile::SeekCurrent(int aiPosition) {
    if (pSaveLoadManager->GetSimulatedMode())
        iSimulatedFilePosition += aiPosition;
    else
        pFile->Seek(aiPosition, NiFile::ms_iSeekCur);
}

BGSSaveLoadFile *BGSSaveLoadFile::CreateFileA(const char *apFileName, bool abWrite, unsigned int aiBufferSize) {
    AutoMemContext memContext(MC_GAME_SAVELOAD, true, BS_FILE, 125);
    return new BGSSaveLoadFile(apFileName, abWrite, aiBufferSize);
}

bool BGSSaveLoadFileEntry::SaveGame() {
    if (BGSSaveLoadManager::IsSaveFileNameGenerated(pFileName) || BGSSaveLoadManager::IsSaveFileNameAutosave(pFileName) ||
        BGSSaveLoadManager::IsSaveFileNameQuicksave(pFileName) || BGSSaveLoadManager::IsSaveFileNameExitsave(pFileName)) {
        if (!pSaveLoadManager->SaveGame(0, iDeviceID, 0, true))
            return false;
        pSaveLoadManager->DeleteSaveFile(pFileName, iDeviceID, false);
        pSaveLoadManager->RemoveSaveGame(this);
        return true;
    }
    if (pSaveLoadManager->SaveGame(pFileName, iDeviceID, 0, true)) {
        pSaveLoadManager->RemoveSaveGame(this);
        return true;
    }
    return false;
}

bool BGSSaveLoadFileEntry::LoadGame() {
    return pSaveLoadManager->LoadGame(pFileName, iDeviceID, 0, true, false);
}

void BGSSaveLoadFileEntry::DeleteGame() {
    pSaveLoadManager->DeleteSaveFile(pFileName, iDeviceID, false);
    pSaveLoadManager->RemoveSaveGame(this);
}

bool BGSSaveLoadFileEntry::IsExitsave() {
    return BGSSaveLoadManager::IsSaveFileNameExitsave(pFileName);
}

bool BGSSaveLoadFileEntry::IsQuicksave() {
    return BGSSaveLoadManager::IsSaveFileNameQuicksave(pFileName);
}

bool BGSSaveLoadFileEntry::IsAutosave() {
    return BGSSaveLoadManager::IsSaveFileNameAutosave(pFileName);
}

bool BGSSaveLoadFileEntry::IsModded() {
    return BGSSaveLoadManager::IsSaveFileNameModded(pFileName);
}

bool BGSSaveLoadFileEntry::IsCorrupt() {
    if (bCorrupt)
        return true;
    LoadData();
    return bCorrupt;
}

void BGSSaveLoadFileEntry::SetSaveTime(unsigned int auiLow, unsigned int auiHigh) {
    SaveTime.dwLowDateTime = auiLow;
    SaveTime.dwHighDateTime = auiHigh;
}

unsigned int BGSSaveLoadFileEntry::GetScreenshotHeight(UI_SCREENSHOT_TYPE type) {
    LoadData();
    if (type == UIST_SCENE)
        return iScreenshotHeight;
    return 0;
}

unsigned int BGSSaveLoadFileEntry::GetScreenShotsSize() {
    LoadData();
    unsigned int uiScreenshotWidth = iScreenshotWidth;
    LoadData();
    return iScreenshotHeight * uiScreenshotWidth << 2;
}

const char *BGSSaveLoadFileEntry::GetPlayTime() {
    if (!pPlayTime)
        LoadData();
    return pPlayTime;
}

void BGSSaveLoadFileEntry::GetSaveCreationFileTime(_FILETIME &arFileTime) {
    if (SaveTime.dwHighDateTime == 0 && SaveTime.dwLowDateTime == 0)
        LoadData();
    arFileTime = SaveTime;
}

unsigned int BGSSaveLoadFileEntry::GetPlayerLevel() {
    if (iPlayerLevel == 0xFFFFFFFF)
        LoadData();
    return iPlayerLevel;
}

void BGSSaveLoadFileEntry::SetNeedsSync(bool aNeedsSync) {
    NeedsSync = aNeedsSync;
}

bool BGSSaveLoadFileEntry::GetNeedsSync() const {
    return NeedsSync;
}
