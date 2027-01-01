#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthread.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssavedatasystemutilityimage.h"
#include "game/gameenums.h"
#include "game/savegame/bgssaveloaddefines.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSSaveLoadFile;
class BGSSaveLoadFileEntry;
class BGSSaveLoadThread;
class BSSaveDataSystemUtilityFile;
class BSTArrayHeapAllocator;
class NiTexture;
struct SavefileMetadata;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
namespace SPECIALMenuEvent { struct NameChangedEvent; }

class BGSSaveLoadThread : public BSThread {
public:
    enum THREAD_TASK {
        THREAD_TASK_SAVE_ON_DISK = 1,
        THREAD_TASK_AUTO_SAVE_ON_DISK,
        THREAD_TASK_LOAD_SAVE_LIST = 4,
        THREAD_TASK_TEST_DISK_SPACE = 8,
    };
    struct AsyncRequest {
        AsyncRequest();
        unsigned int TaskTypeID;  // 0x0
        BGSSaveLoadFile * Savefile;  // 0x8
        void (*TaskFinishedCB)(bool);  // 0x10
        BSFixedString PreviousSaveToDelete;  // 0x18
    };
    BGSSaveLoadThread();
    virtual unsigned int ThreadProc();
    void RequestTask(const BGSSaveLoadThread::AsyncRequest & aRequest);
    void Shutdown();
    bool QBusy() const;
private:
    void ExecuteTask();
    bool IsRunnning;  // 0x50
    bool IsBusy;  // 0x51
    BSEventFlag HaveTask;  // 0x58
    BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8> AsyncSaveLoadOperationQueue;  // 0x80
};

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    enum SAVEFILE_TYPE {
        SAVEFILE_SCREENSHOT,
        SAVEFILE_LOAD,
        SAVEFILE_SAVE,
    };
    enum SAVEFILE_CATEGORY {
        SAVEFILE_USER,
        SAVEFILE_AUTO,
        SAVEFILE_QUICK,
        SAVEFILE_EXIT,
    };
    enum QUEUED_TASK {
        QUEUED_AUTO_SAVE = 1,
        QUEUED_FORCE_SAVE,
        QUEUED_LOAD_MOST_RECENT_SAVE = 4,
        QUEUED_QUICK_SAVE = 8,
        QUEUED_QUICK_LOAD = 16,
        QUEUED_QUICK_NEW_SAVE = 32,
        QUEUED_LOAD_GAME = 64,
        QUEUED_SYS_UTIL_LOAD_GAME = 128,
        QUEUED_MISSING_CONTENT_LOAD = 256,
        QUEUED_AUTO_SAVE_COMMIT = 512,
        QUEUED_QUICK_SAVE_COMMIT = 0x400,
        QUEUED_CAPTURE_FACE_GEN = 0x800,
        QUEUED_BUILD_SAVE_GAME_LIST = 0x1000,
        QUEUED_REFRESH_SCREENSHOT = 0x2000,
        QUEUED_SAVE_AND_QUIT = 0x4000,
        QUEUED_CONFIRM_MODS_LOAD = 0x8000,
        QUEUED_SAVE_AND_QUIT_TO_DESKTOP = 0x10000,
    };
    BGSSaveLoadManager();
    virtual ~BGSSaveLoadManager();
    static void Create();
    static void Destroy();
    void GetSaveDirectoryPath(char * apDirectoryPath);
    void GetFullFileName(const char * apFileName, char * apFullFileName);
    void GetFullPath(const char * apFileName, char * apFullPath, bool abWrite);
    BGSSaveLoadFile * OpenSaveFile(const char * apFileName, bool abWrite, BGSSaveLoadManager::SAVEFILE_TYPE aeBufferType, int aiDeviceID);
    void CloseSaveFile(BGSSaveLoadFile * apFile, bool abWrite);
    void DeleteSaveFile(const char * apFileName, int aiDeviceID, bool abSkipRemainingSavesCheck);
    void CheckAvailableDiskSpace();
    unsigned int GetSaveFileSize(const char * apFileName);
    bool SaveGame(const char * apFileName, int aiDeviceID, unsigned int auiOutputStats, bool abCompress);
    bool SaveGameOnMemory(BGSSaveLoadFile * apFile, int aiDeviceID, unsigned int auiOutputStats, bool abCompress);
    bool SaveGameOnDisk(BGSSaveLoadFile * apfile, bool abAutoSave);
    bool LoadGame(const char * apFileName, int aiDeviceID, unsigned int auiOutputStats, bool aCheckForMods, bool abIgnoreMissingContent);
    bool DoLoadGame(const char * apFileName, int aiDeviceID, unsigned int auiOutputStats, bool aCheckForMods, bool abIgnoreMissingContent);
    void Quicksave();
    bool Quickload();
    void Autosave();
    void ForceSave();
    bool IsSavingAllowed() const;
    bool CanSave(int aiDeviceID) const;
    void SetSavingAllowed(bool);
    bool IsLoadingAllowed() const;
    bool IsAutosaveTimerUp() const;
    void ConvertSaveGames();
    int GetMajorVersion();
    unsigned char GetMinorVersion();
    void GetVersionInfo(char * apVersionInfo, unsigned int aiSize);
    bool GetSimulatedMode();
    void BuildSaveGameList(unsigned __int64 aPlayerID);
    void CalculateSaveGameNumbers(unsigned __int64 aPlayerID);
    bool HasSaveGames();
    void DeleteSaveGameList();
    BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> & GetSaveGameList();
    bool QIsSaveGameListBuilt() const;
    unsigned __int64 QSaveGameListBuildID() const;
    unsigned int GetSaveGameCount() const;
    void RemoveSaveGame(BGSSaveLoadFileEntry * apFileEntry);
    bool UpdatePlayerIDUsed(unsigned __int64 aPlayerID);
    void GenerateSaveFileName(char * apSaveFileName, bool abDisplayOnly, BGSSaveLoadManager::SAVEFILE_CATEGORY aSaveCategory);
    void ScrubFileName(char * apFileName);
    static bool IsSaveFileNameGenerated(const char * apSaveFileName);
    static bool IsSaveFileNameAutosave(const char * apSaveFileName);
    static bool IsSaveFileNameExitsave(const char * apSaveFileName);
    static bool IsSaveFileNameQuicksave(const char * apSaveFileName);
    static bool IsSaveFileNameModded(const char * apSaveFileName);
    bool IsSaveFileNameCustom(const char * apSaveFileName) const;
    void GetPlayerLocationName(char * apLocationName) const;
    void GetPlayTimeString(char *, bool);
    void GetPlayTimeStringNice(char * apPlayTimeString);
    void GetCreationTimeStringNice(char * apPlayTimeString);
    unsigned int GetSaveGameNumber();
    bool HasMostRecentSaveGame();
    void SetMostRecentSaveGame(const char * apSaveFileName, int aiDeviceID);
    bool LoadMostRecentSaveGame();
    void SetSaveDataFile(BGSSaveLoadFile * apSaveLoadFile);
    bool ExecuteSystemUtilitySave(BGSSaveLoadManager::SAVEFILE_CATEGORY aSaveCategory, bool abForcedSave);
    bool ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock);
    bool QReturnedFromSystemUtility();
    bool QSystemUtilityLoadDataComplete();
    bool ExecuteLoadGameFromSystemUtilityData(bool abIgnoreMissingContent);
    bool ExecuteSystemUtilityDelete();
    void SetSystemUtilitySaveCompleteCallback(void (*apCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&));
    void SetSystemUtilityLoadCompleteCallback(void (*apCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&));
    void SetSaveDataCreateImage(BSSaveDataSystemUtilityImage &);
    void SetSaveDataBackgroundImage(BSSaveDataSystemUtilityImage &);
    void CopySaveGames(bool bFromMemoryStick);
    void BufferSceneScreenShot();
    void ResetQueuedTasks();
    void QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_TASK aeQueuedTask);
    void QueueBuildSaveGameList(void (*apTaskFinishedCB)(bool));
    void QueueLoadGame(BGSSaveLoadFileEntry * apQueuedEntry);
    void QueueCheckAvailableDiskSpace();
    void UpdateQueuedTasks();
    void FillPlayerIDNameMap();
    void ClearPlayerIDNameMap();
    void SetCurrentPlayerID(unsigned __int64 aPlayerID);
    void UpdateCurrentPlayerID(bool abRebuildList);
    unsigned __int64 QCurrentPlayerID() const;
    unsigned __int64 QDisplayPlayerID() const;
    void GetDisplayPlayerName(unsigned __int64 aPlayerID, BSFixedString & arName) const;
    void ChangeDisplayPlayerID(unsigned __int64 aNewID);
    void CreateNewPlayerID();
    void RemovePlayerID(unsigned __int64 aID);
    bool HasMultipleCharacters();
    virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &, BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
    BGSSaveLoadThread & QSaveLoadTasksThread();
    bool HasQueuedSaveLoadTask();
    void CleanUpSaveLoadFile();
protected:
    void StartSaveGame();
    void EndSaveGame();
    void StartLoadGame();
    void EndLoadGame();
    void SaveGameHeader(BGSSaveLoadFile * apFile);
    bool LoadGameHeader(BGSSaveLoadFile * apFile, bool aPushLevelInformationToLoadingMenu);
    BGSSaveLoadFileEntry * AddSaveGame(const SavefileMetadata & arSaveMetaData, int aiDeviceID);
    NiPointer<NiTexture> GetScreenShot(UI_SCREENSHOT_TYPE type) const;
    void SendSaveLoadMessageEvent(SaveLoadMessageType aeSaveLoadMessageType);
    static void SysUtilSaveCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile *& apSaveDataFile);
    static void SysUtilLoadCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile *& apSaveDataFile);
    static void SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT);
    BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> SaveGameListA;  // 0x8
    bool bIsSaveListBuilt;  // 0x20
    unsigned int iSaveGameCount;  // 0x24
    unsigned int iCurrentSaveGameNumber;  // 0x28
    unsigned __int64 SaveGameListBuildID;  // 0x30
    unsigned int uiCurrentAutoSaveNumber;  // 0x38
    bool bSimulatedMode;  // 0x3c
    bool bAutosaveDisabledForDiskspace;  // 0x3d
    unsigned int uiQueuedTasks;  // 0x40
    unsigned int SaveOperationDelayCounter;  // 0x44
    BGSSaveLoadFileEntry * pQueuedEntryToLoad;  // 0x48
    unsigned __int64 uiLastSaveTime;  // 0x50
    bool bSavingAllowed;  // 0x58
    char * pMostRecentSaveGame;  // 0x60
    int iMostRecentSaveGameDeviceID;  // 0x68
    BSTHashMap<unsigned __int64, BSFixedString, BSTDefaultScatterTable> PlayerIDNameMap;  // 0x70
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> EditorIdLocationMap;  // 0xa0
    unsigned __int64 CurrentPlayerID;  // 0xd0
    unsigned __int64 DisplayPlayerID;  // 0xd8
    BSFixedString SavefileNameToDelete;  // 0xe0
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> AutosaveFileNames;  // 0xe8
    BSFixedString QuicksaveFileName;  // 0x118
    BSFixedString ExitsaveFileName;  // 0x120
    bool bHasSaveData;  // 0x128
    BGSSaveLoadFile * pSaveLoadFile;  // 0x130
    bool bReturnedFromSysUtil;  // 0x138
    bool bSysUtilLoadDataComplete;  // 0x139
    void (*pSysUtilSaveCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);  // 0x140
    void (*pSysUtilLoadCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);  // 0x148
    BSSaveDataSystemUtilityImage SaveDataCreateImage;  // 0x150
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;  // 0x168
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;  // 0x180
    NiPointer<NiTexture> spScreenshot[1];  // 0x198
    BGSSaveLoadThread SaveLoadTasksThread;  // 0x200
};
