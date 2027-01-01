#pragma once
#include "bscore/bstarray.h"
#include "bssystemutilities/bsmsgdialogsystemutility.h"

class BSFixedString;
class BSGameDataSystemUtility;
class BSTArrayHeapAllocator;
namespace BSResource { class LooseFileLocation; }

enum GAMEDATA_STATUS {
    GAMEDATA_STATUS_NOT_READY,
    GAMEDATA_STATUS_BUSY,
    GAMEDATA_STATUS_OK,
    GAMEDATA_STATUS_ERROR,
    GAMEDATA_STATUS_FULL,
};

class BSGameDataSystemUtility {
public:
    virtual ~BSGameDataSystemUtility();
    virtual void DoMessage(const char *, BSMsgDialogSystemUtility::INPUT_STYLE, BSMsgDialogSystemUtility::USER_RESPONSE);
    virtual void FindAndRegisterDLC(bool AllowRegisteringDLC);
    virtual void EnumerateDLCPackages(bool aWarnAboutNewDLC);
    virtual void UnregisterDLC(unsigned int aDLCIndex);
private:
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoCheckSpace(int);
    virtual void DoDataInit(int);
public:
    static BSGameDataSystemUtility & QInstance();
    void Initialize();
    void Destroy();
    const bool QBootCheckStatus() const;
    bool QActive();
    bool QNewGameData() const;
    void CheckSpace(int aiRequestSize);
    void DataInit(int aiRequestSize);
    unsigned int QTotalModSpaceKB() const { return _TotalModSpaceKB; }
    unsigned int QErrorNeededSpaceKB() const;
    GAMEDATA_STATUS QStatus() const;
    const char * QGameDataDir() const;
    const char * QModsStagingDir() const { return cModsStagingDirectory; }
    const char * QTempDownloadDir() const;
    const char * QCacheDrivePartitionPrefix(unsigned int auiPartitionIndex) const;
    unsigned int QNumCacheDrivePartitions() const;
    const unsigned int QAppType() const;
    const unsigned int QAttributes() const;
    bool QPatchBoot() const;
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & QPatchFiles() const;
    bool QDLCNewlyInstalled() const { return DLCNewlyInstalled; }
    void SetDLCNewlyInstalled(bool aIsNewlyInstalled) { DLCNewlyInstalled = aIsNewlyInstalled; }
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & QDLCArchives() const { return DLCArchives; }
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & QDLCMasterFilesAndPlugins() const { return DLCMasterFilesAndPlugins; }
    void RemoveFromDLCArchiveList(const char *);
    void RemoveFromDLCMasterFilePluginList(const char *);
    static unsigned int GetCCFileCount();
    static bool IsCCFile(const char * apFilename);
    static const char * GetCCFile(unsigned int aIndex);
    static bool IsDLCMasterFile(const char * apESMname);
    static bool IsDLCMasterOrCCFile(const char * apFilename);
    static bool ShouldRegisterArchive(const char * apArchiveFileName);
    static const char * GetDLCMasterFile(unsigned int aIndex);
    static const char * GetDLCTitleForDLCMasterFile(const char * apMasterFileName);
protected:
    BSGameDataSystemUtility();
public:
    static const unsigned int DLCMasterFileCount;
protected:
    static const unsigned int GAMEDATA_PATH_MAX;
    static const unsigned int MAX_NUM_DLC_LOCATIONS;
    bool bBootCheck;  // 0x8
    bool bIsActive;  // 0x9
    bool bNewGameData;  // 0xa
    volatile GAMEDATA_STATUS eGameDataStatus_;  // 0xc
    char cGameDataDir[1055];  // 0x10
    unsigned int _TotalModSpaceKB;  // 0x430
    unsigned int uiErrNeedSizeKB;  // 0x434
    const char ** pcCacheDrivePartitionPrefixesA;  // 0x438
    unsigned int uiNumCacheDrivePartitions;  // 0x440
    unsigned int uiAppType;  // 0x444
    unsigned int uiAttributes;  // 0x448
    char cModsStagingDirectory[260];  // 0x44c
    char cTempDownloadDirectory[260];  // 0x550
    BSTArray<BSFixedString, BSTArrayHeapAllocator> PatchFiles;  // 0x658
    bool bPatchBoot;  // 0x670
    bool DLCNewlyInstalled;  // 0x671
    unsigned int UnreservedDLCLocationsIndex;  // 0x674
    BSResource::LooseFileLocation * DLCLocations[7];  // 0x678
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCArchives;  // 0x6b0
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCMasterFilesAndPlugins;  // 0x6c8
};
