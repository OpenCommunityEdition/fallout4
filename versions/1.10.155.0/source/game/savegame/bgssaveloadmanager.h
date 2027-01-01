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
        AsyncRequest() : TaskTypeID(0), Savefile(nullptr), TaskFinishedCB(nullptr) {}

        unsigned int TaskTypeID;
        BGSSaveLoadFile *Savefile;
        void (*TaskFinishedCB)(bool);
        BSFixedString PreviousSaveToDelete;
    };
    BGSSaveLoadThread() : IsRunnning(true), IsBusy(false), HaveTask(false, false, nullptr) {}
    virtual unsigned int ThreadProc();
    void RequestTask(const BGSSaveLoadThread::AsyncRequest &aRequest);
    void Shutdown();
    bool QBusy() const { return IsBusy; }
private:
    void ExecuteTask();
    bool IsRunnning;
    bool IsBusy;
    BSEventFlag HaveTask;
    BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8> AsyncSaveLoadOperationQueue;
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
    void GetSaveDirectoryPath(char *apDirectoryPath);
    void GetFullFileName(const char *apFileName, char *apFullFileName);
    void GetFullPath(const char *apFileName, char *apFullPath, bool abWrite);
    BGSSaveLoadFile *OpenSaveFile(const char *apFileName, bool abWrite, BGSSaveLoadManager::SAVEFILE_TYPE aeBufferType, int aiDeviceID);
    void CloseSaveFile(BGSSaveLoadFile *apFile, bool abWrite);
    void DeleteSaveFile(const char *apFileName, int aiDeviceID, bool abSkipRemainingSavesCheck);
    void CheckAvailableDiskSpace();
    unsigned int GetSaveFileSize(const char *apFileName);
    bool SaveGame(const char *apFileName, int aiDeviceID, unsigned int auiOutputStats, bool abCompress);
    bool SaveGameOnMemory(BGSSaveLoadFile *apFile, int aiDeviceID, unsigned int auiOutputStats, bool abCompress);
    bool SaveGameOnDisk(BGSSaveLoadFile *apfile, bool abAutoSave);
    bool LoadGame(const char *apFileName, int aiDeviceID, unsigned int auiOutputStats, bool aCheckForMods, bool abIgnoreMissingContent);
    bool DoLoadGame(const char *apFileName, int aiDeviceID, unsigned int auiOutputStats, bool aCheckForMods, bool abIgnoreMissingContent);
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
    void GetVersionInfo(char *apVersionInfo, unsigned int aiSize);
    bool GetSimulatedMode() { return bSimulatedMode; }
    void BuildSaveGameList(unsigned __int64 aPlayerID);
    void CalculateSaveGameNumbers(unsigned __int64 aPlayerID);
    bool HasSaveGames();
    void DeleteSaveGameList();
    BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &GetSaveGameList();
    bool QIsSaveGameListBuilt() const { return bIsSaveListBuilt; }
    unsigned __int64 QSaveGameListBuildID() const { return SaveGameListBuildID; }
    unsigned int GetSaveGameCount() const { return iSaveGameCount; }
    void RemoveSaveGame(BGSSaveLoadFileEntry *apFileEntry);
    bool UpdatePlayerIDUsed(unsigned __int64 aPlayerID);
    void GenerateSaveFileName(char *apSaveFileName, bool abDisplayOnly, BGSSaveLoadManager::SAVEFILE_CATEGORY aSaveCategory);
    void ScrubFileName(char *apFileName);
    static bool IsSaveFileNameGenerated(const char *apSaveFileName);
    static bool IsSaveFileNameAutosave(const char *apSaveFileName);
    static bool IsSaveFileNameExitsave(const char *apSaveFileName);
    static bool IsSaveFileNameQuicksave(const char *apSaveFileName);
    static bool IsSaveFileNameModded(const char *apSaveFileName);
    bool IsSaveFileNameCustom(const char *apSaveFileName) const;
    void GetPlayerLocationName(char *apLocationName) const;
    void GetPlayTimeString(char *, bool);
    void GetPlayTimeStringNice(char *apPlayTimeString);
    void GetCreationTimeStringNice(char *apPlayTimeString);
    unsigned int GetSaveGameNumber() { return iCurrentSaveGameNumber; }
    bool HasMostRecentSaveGame();
    void SetMostRecentSaveGame(const char *apSaveFileName, int aiDeviceID);
    bool LoadMostRecentSaveGame();
    void SetSaveDataFile(BGSSaveLoadFile *apSaveLoadFile) { pSaveLoadFile = apSaveLoadFile; }
    bool ExecuteSystemUtilitySave(BGSSaveLoadManager::SAVEFILE_CATEGORY aSaveCategory, bool abForcedSave);
    bool ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock);
    bool QReturnedFromSystemUtility();
    bool QSystemUtilityLoadDataComplete();
    bool ExecuteLoadGameFromSystemUtilityData(bool abIgnoreMissingContent);
    bool ExecuteSystemUtilityDelete();

    void SetSystemUtilitySaveCompleteCallback(void (*apCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&)) {
        pSysUtilSaveCompleteCallback = apCallback;
    }

    void SetSystemUtilityLoadCompleteCallback(void (*apCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&)) {
        pSysUtilLoadCompleteCallback = apCallback;
    }

    void SetSaveDataCreateImage(BSSaveDataSystemUtilityImage &);
    void SetSaveDataBackgroundImage(BSSaveDataSystemUtilityImage &);
    void CopySaveGames(bool bFromMemoryStick);
    void BufferSceneScreenShot();
    void ResetQueuedTasks() { uiQueuedTasks = 0; }
    void QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_TASK aeQueuedTask);
    void QueueBuildSaveGameList(void (*apTaskFinishedCB)(bool));

    void QueueLoadGame(BGSSaveLoadFileEntry *apQueuedEntry) {
        pQueuedEntryToLoad = apQueuedEntry;
        uiQueuedTasks |= QUEUED_LOAD_GAME;
    }

    void QueueCheckAvailableDiskSpace();
    void UpdateQueuedTasks();
    void FillPlayerIDNameMap();
    void ClearPlayerIDNameMap();
    void SetCurrentPlayerID(unsigned __int64 aPlayerID);
    void UpdateCurrentPlayerID(bool abRebuildList);

    template <class Functor>
    void ForEachPlayerIDandName(const Functor &arFunctor) const {
        PlayerIDNameMap.ForEach(arFunctor);
    }

    unsigned __int64 QCurrentPlayerID() const { return CurrentPlayerID; }
    unsigned __int64 QDisplayPlayerID() const { return DisplayPlayerID; }
    void GetDisplayPlayerName(unsigned __int64 aPlayerID, BSFixedString &arName) const;
    void ChangeDisplayPlayerID(unsigned __int64 aNewID);
    void CreateNewPlayerID();
    void RemovePlayerID(unsigned __int64 aID);
    bool HasMultipleCharacters() { return PlayerIDNameMap.QSize() > 1; }
    virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &,
                                              BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
    BGSSaveLoadThread &QSaveLoadTasksThread() { return SaveLoadTasksThread; }
    bool HasQueuedSaveLoadTask();
    void CleanUpSaveLoadFile();
protected:
    void StartSaveGame();
    void EndSaveGame();
    void StartLoadGame();
    void EndLoadGame();
    void SaveGameHeader(BGSSaveLoadFile *apFile);
    bool LoadGameHeader(BGSSaveLoadFile *apFile, bool aPushLevelInformationToLoadingMenu);
    BGSSaveLoadFileEntry *AddSaveGame(const SavefileMetadata &arSaveMetaData, int aiDeviceID);
    NiPointer<NiTexture> GetScreenShot(UI_SCREENSHOT_TYPE type) const;
    void SendSaveLoadMessageEvent(SaveLoadMessageType aeSaveLoadMessageType);
    static void SysUtilSaveCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile *&apSaveDataFile);
    static void SysUtilLoadCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile *&apSaveDataFile);
    static void SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT);
    BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    unsigned __int64 SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry *pQueuedEntryToLoad;
    unsigned __int64 uiLastSaveTime;
    bool bSavingAllowed;
    char *pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    BSTHashMap<unsigned __int64, BSFixedString, BSTDefaultScatterTable> PlayerIDNameMap;
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> EditorIdLocationMap;
    unsigned __int64 CurrentPlayerID;
    unsigned __int64 DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> AutosaveFileNames;
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile *pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void (*pSysUtilSaveCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);
    void (*pSysUtilLoadCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
    NiPointer<NiTexture> spScreenshot[1];
    BGSSaveLoadThread SaveLoadTasksThread;
};
