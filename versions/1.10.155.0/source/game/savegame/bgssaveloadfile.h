#pragma once
#include <limits.h>
#include <windows.h>
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "game/savegame/bgssaveloaddefines.h"

class BGSSaveLoadFile;
class BSFile;
class NiTexture;
template <class T> class NiPointer;

class BGSSaveLoadFile {
public:
    BGSSaveLoadFile(const char *apFileName, bool abWrite, unsigned int aiBufferSize);
    ~BGSSaveLoadFile();
    unsigned __int64 Read(void *apBuffer, unsigned __int64 aiBytes);
    unsigned __int64 Write(const void *apBuffer, unsigned __int64 aiBytes);
    bool Open();
    unsigned int GetFilePosition();
    unsigned int GetFileSize();
    void SeekSet(int aiPosition);
    void SeekCurrent(int aiPosition);
    const char *GetFileName();
    static BGSSaveLoadFile *CreateFileA(const char *apFileName, bool abWrite, unsigned int aiBufferSize);
    void SetSaveFileName(const char *apFileName);
    const char *GetSaveFileName() { return pSaveFileName; }
    BSFile *QFile() { return pFile; }
    unsigned int GetSimulatedFileSize() { return iSimulatedFileSize; }
protected:
    char pSaveFileName[260];
    BSFile *pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;
};

class BGSSaveLoadFileEntry {
public:
    BGSSaveLoadFileEntry(const char *apFileName, int aiDeviceID);
    ~BGSSaveLoadFileEntry();
    bool SaveGame();
    bool LoadGame();
    void DeleteGame();
    const char *QFileName() const { return pFileName; }

    unsigned int GetSaveGameNumber() {
        if (uiSaveGameNumber == UINT_MAX)
            LoadData();
        return uiSaveGameNumber;
    }

    const char *GetPlayerName() {
        LoadData();
        return pPlayerName;
    }

    const char *GetPlayerTitle() {
        LoadData();
        return pPlayerTitle;
    }

    unsigned int GetPlayerLevel();

    void GetPlayerLevelProgress(float &afProgress, float &afThreshold) {
        LoadData();
        afProgress = fLevelProgress;
        afThreshold = fLevelThreshold;
    }

    const char *GetLocation() {
        if (!pLocation)
            LoadData();
        return pLocation;
    }

    const char *GetPlayTime();
    const char *GetRaceName();

    unsigned int GetScreenshotWidth() {
        LoadData();
        return iScreenshotWidth;
    }

    unsigned int GetScreenshotHeight(UI_SCREENSHOT_TYPE type);

    unsigned int GetScreenshotHeight() {
        LoadData();
        return iScreenshotHeight;
    }

    unsigned int GetScreenshotOffset();
    bool GetNeedsSync() const;
    void GetScreenshot(UI_SCREENSHOT_TYPE type, NiPointer<NiTexture> &aspTexture, BSGraphics::Usage aeUsage);
    void GetSaveCreationFileTime(_FILETIME &arFileTime);
    void CalculateFileTime();
    void GetFileTime(_FILETIME &arFileTime) const { arFileTime = FileTime; }
    void SetFileTime(const _FILETIME &);
    int QVersion() const { return iVersion; }
    void SetSaveGameNumber(unsigned int auiNum) { uiSaveGameNumber = auiNum; }

    void SetPlayerName(char *apString) {
        delete[] pPlayerName;
        pPlayerName = apString;
    }

    void SetPlayerTitle(char *);
    void SetPlayerLevel(unsigned int aiLevel) { iPlayerLevel = aiLevel; }

    void SetPlayerLevelProgress(float afProgress, float afThreshold) {
        fLevelProgress = afProgress;
        fLevelThreshold = afThreshold;
    }

    void SetLocation(char *apString) {
        delete[] pLocation;
        pLocation = apString;
    }

    void SetPlayTime(char *apString) {
        delete[] pPlayTime;
        pPlayTime = apString;
    }

    void SetRaceName(char *apString) {
        delete[] pRaceName;
        pRaceName = apString;
    }

    void SetScreenshotWidth(unsigned int aiNum) { iScreenshotWidth = aiNum; }
    void SetScreenshotHeight(unsigned int aiNum) { iScreenshotHeight = aiNum; }
    void SetScreenshotOffset(unsigned int aiNum) { iScreenshotOffset = aiNum; }
    void SetVersion(int aiVersion) { iVersion = aiVersion; }
    void SetSaveTime(unsigned int auiLow, unsigned int auiHigh);
    void SetSaveTime(const _FILETIME &);
    unsigned int GetScreenShotsSize();
    void SetNeedsSync(bool aNeedsSync);
    void SetLoaded() { bLoaded = true; }
    void SetCorrupt() { bCorrupt = true; }
    bool IsExitsave();
    bool IsQuicksave();
    bool IsAutosave();
    bool IsModded();
    bool IsCorrupt();
    bool IsLoaded() { return bLoaded; }
protected:
    void LoadData(BGSSaveLoadFile *apFile);
    void LoadData();
    char *pFileName;
    char *pPlayerName;
    char *pPlayerTitle;
    char *pLocation;
    char *pPlayTime;
    char *pRaceName;
    int iVersion;
    unsigned int uiSaveGameNumber;
    unsigned int iPlayerLevel;
    float fLevelProgress;
    float fLevelThreshold;
    unsigned int iScreenshotWidth;
    unsigned int iScreenshotHeight;
    unsigned int iScreenshotOffset;
    _FILETIME FileTime;
    _FILETIME SaveTime;
    int iDeviceID;
    bool bLoaded;
    bool bCorrupt;
    bool NeedsSync;
};
