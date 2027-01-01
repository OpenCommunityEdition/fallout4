#pragma once
#include <windows.h>
#include "bsgraphics/bsgraphicstypes.h"
#include "game/savegame/bgssaveloaddefines.h"

class BGSSaveLoadFile;
class BSFile;
class NiTexture;
template <class T> class NiPointer;

class BGSSaveLoadFile {
public:
    BGSSaveLoadFile(const char * apFileName, bool abWrite, unsigned int aiBufferSize);
    ~BGSSaveLoadFile();
    unsigned __int64 Read(void * apBuffer, unsigned __int64 aiBytes);
    unsigned __int64 Write(const void * apBuffer, unsigned __int64 aiBytes);
    bool Open();
    unsigned int GetFilePosition();
    unsigned int GetFileSize();
    void SeekSet(int aiPosition);
    void SeekCurrent(int aiPosition);
    const char * GetFileName();
    static BGSSaveLoadFile * CreateFileA(const char * apFileName, bool abWrite, unsigned int aiBufferSize);
    void SetSaveFileName(const char * apFileName);
    const char * GetSaveFileName();
    BSFile * QFile();
    unsigned int GetSimulatedFileSize();
protected:
    char pSaveFileName[260];  // 0x0
    BSFile * pFile;  // 0x108
    unsigned int iSimulatedFileSize;  // 0x110
    unsigned int iSimulatedFilePosition;  // 0x114
};

class BGSSaveLoadFileEntry {
public:
    BGSSaveLoadFileEntry(const char * apFileName, int aiDeviceID);
    ~BGSSaveLoadFileEntry();
    bool SaveGame();
    bool LoadGame();
    void DeleteGame();
    const char * QFileName() const;
    unsigned int GetSaveGameNumber();
    const char * GetPlayerName();
    const char * GetPlayerTitle();
    unsigned int GetPlayerLevel();
    void GetPlayerLevelProgress(float & afProgress, float & afThreshold);
    const char * GetLocation();
    const char * GetPlayTime();
    const char * GetRaceName();
    unsigned int GetScreenshotWidth();
    unsigned int GetScreenshotHeight(UI_SCREENSHOT_TYPE type);
    unsigned int GetScreenshotHeight();
    unsigned int GetScreenshotOffset();
    bool GetNeedsSync() const;
    void GetScreenshot(UI_SCREENSHOT_TYPE type, NiPointer<NiTexture> & aspTexture, BSGraphics::Usage aeUsage);
    void GetSaveCreationFileTime(_FILETIME & arFileTime);
    void CalculateFileTime();
    void GetFileTime(_FILETIME & arFileTime) const;
    void SetFileTime(const _FILETIME &);
    int QVersion() const;
    void SetSaveGameNumber(unsigned int auiNum);
    void SetPlayerName(char * apString);
    void SetPlayerTitle(char *);
    void SetPlayerLevel(unsigned int aiLevel);
    void SetPlayerLevelProgress(float afProgress, float afThreshold);
    void SetLocation(char * apString);
    void SetPlayTime(char * apString);
    void SetRaceName(char * apString);
    void SetScreenshotWidth(unsigned int aiNum);
    void SetScreenshotHeight(unsigned int aiNum);
    void SetScreenshotOffset(unsigned int aiNum);
    void SetVersion(int aiVersion);
    void SetSaveTime(unsigned int auiLow, unsigned int auiHigh);
    void SetSaveTime(const _FILETIME &);
    unsigned int GetScreenShotsSize();
    void SetNeedsSync(bool aNeedsSync);
    void SetLoaded();
    void SetCorrupt();
    bool IsExitsave();
    bool IsQuicksave();
    bool IsAutosave();
    bool IsModded();
    bool IsCorrupt();
    bool IsLoaded();
protected:
    void LoadData(BGSSaveLoadFile * apFile);
    void LoadData();
    char * pFileName;  // 0x0
    char * pPlayerName;  // 0x8
    char * pPlayerTitle;  // 0x10
    char * pLocation;  // 0x18
    char * pPlayTime;  // 0x20
    char * pRaceName;  // 0x28
    int iVersion;  // 0x30
    unsigned int uiSaveGameNumber;  // 0x34
    unsigned int iPlayerLevel;  // 0x38
    float fLevelProgress;  // 0x3c
    float fLevelThreshold;  // 0x40
    unsigned int iScreenshotWidth;  // 0x44
    unsigned int iScreenshotHeight;  // 0x48
    unsigned int iScreenshotOffset;  // 0x4c
    _FILETIME FileTime;  // 0x50
    _FILETIME SaveTime;  // 0x58
    int iDeviceID;  // 0x60
    bool bLoaded;  // 0x64
    bool bCorrupt;  // 0x65
    bool NeedsSync;  // 0x66
};
