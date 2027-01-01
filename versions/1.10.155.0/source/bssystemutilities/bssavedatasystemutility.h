#pragma once
#include <windows.h>
#include "bscore/bsstring.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

class BSFixedString;
class BSSaveDataSystemUtility;
class BSSaveDataSystemUtilityFile;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class BSSaveDataSystemUtility {
public:
    enum RESULT {
        RESULT_SUCCESS,
        RESULT_CANCEL,
        RESULT_FAILED,
    };
    enum SAVE_DATA_EVENT {
        SAVE_DATA_EVENT_UNSPECIFIED_FAILURE,
        SAVE_DATA_EVENT_INSUFFICIENT_SPACE_FAILURE,
        SAVE_DATA_EVENT_POST_OP,
    };
    enum RESULT_FAILED_REASON {
        RESULT_FAILED_REASON_NO_DATA,
        RESULT_FAILED_REASON_INSUFFICIENT_SPACE,
        RESULT_FAILED_REASON_DATA_CORRUPT,
        RESULT_FAILED_REASON_UNKNOWN,
    };
    enum OPERATION {
        OPERATION_NONE,
        OPERATION_SAVE,
        OPERATION_LOAD,
        OPERATION_DELETE,
        OPERATION_AUTOSAVE,
        OPERATION_AUTOLOAD,
        OPERATION_QUICKSAVE,
        OPERATION_QUICKLOAD,
        OPERATION_USERDATA_SAVE,
        OPERATION_USERDATA_LOAD,
        OPERATION_WARNDISKSPACE_CHECK,
    };
    class SaveDataEntry {
    public:
        SaveDataEntry() :
            NeedsSynchronization(false) {
            cName[0] = 0;
            LastModifiedTime.dwLowDateTime = 0;
            LastModifiedTime.dwHighDateTime = 0;
        }
        void SetName(const char * apcName);
        const char * QName() { return cName; }
        void SetLastModifiedTime(const _FILETIME &);
        const _FILETIME & QLastModifiedTime() const;
        void SetNeedsSync(bool);
        bool NeedsSync();
        void SetMetadata(const char *);
        const BSStaticStringT<260> & GetMetadata();
    protected:
        static const unsigned int BSSAVEDATASYSTEMUTILITY_MAX_SAVE_DATA_ENTRY_NAME;
        char cName[260];  // 0x0
        _FILETIME LastModifiedTime;  // 0x104
        bool NeedsSynchronization;  // 0x10c
        BSStaticStringT<260> Metadata;  // 0x110
    };
    typedef unsigned __int64 (*TranslateFileIDToPlayerIDFunc)(const char *);
    typedef void (*TranslatePlayerIDToPlayerNameSuffixFunc)(unsigned __int64, BSFixedString &);
    typedef void (*ValidateUserCallback)(bool);
    typedef void (*SaveDataEventCallback)(BSSaveDataSystemUtility::SAVE_DATA_EVENT);
    typedef void (*SaveCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);
    typedef void (*LoadCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);
    typedef void (*DeleteCompleteCallback)(BSSaveDataSystemUtility::RESULT);
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap(BSTHashMap<unsigned __int64, BSFixedString, BSTDefaultScatterTable> & arMap) {}
    virtual BSSaveDataSystemUtilityFile * CreateUtilFile(const char *, NiFile::OpenMode);
    virtual unsigned int GetSaveDataEntries(const char *, BSSaveDataSystemUtility::SaveDataEntry *, unsigned int) { return 0; }
    virtual bool GetMostRecentSaveDataEntry(const char *, BSSaveDataSystemUtility::SaveDataEntry &, bool) { return false; }
    virtual void FormatSaveDataName(char *) {}
    virtual void SaveData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void LoadData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void DeleteData(const char *) {}
    virtual void AutoSaveData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void AutoLoadData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void QuickSaveData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void QuickLoadData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void SaveUserData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void LoadUserData(BSSaveDataSystemUtilityFile * apSaveDataFile) { pSaveDataFile = apSaveDataFile; }
    virtual void CallPlatformSpecificUI() {}
    virtual void WarnMinimumDiskSpaceNotMet() {}
protected:
    virtual bool DoGetCanSave() const { return true; }
    virtual bool DoValidateUser() { return true; }
    virtual bool DoValidateUserAsync(void (*apfnCallback)(bool)) { return true; }
    virtual unsigned __int64 DoGetFreeSpaceSize() const { return 0; }
public:
    static BSSaveDataSystemUtility & QInstance();
    bool GetCanSave() const;
    bool QActive() const { return bIsActive; }
    void SetFilterPlayerID(unsigned __int64 aFilterID) { FilterID = aFilterID; }
    unsigned __int64 QFilterPlayerID() const;
    void SetTranslateFileIDToPlayerIDFunc(unsigned __int64 (*apfnFunc)(const char *)) { pfnTranslateFileIDToPlayerIDFunc = apfnFunc; }
    void SetTranslatePlayerIDToPlayerNameSuffixFunc(void (*apfnFunc)(unsigned __int64, BSFixedString &)) {
        pfnTranslatePlayerIDToPlayerNameSuffixFunc = apfnFunc;
    }
    bool ValidateUser();
    bool ValidateUserAsync(void (*apfnCallback)(bool));
    unsigned __int64 GetFreeSpaceSize() const;
    BSSaveDataSystemUtility::OPERATION QOperation() { return eCurrentOperation; }
    bool GetMostRecentlyAccessedSaveDataEntry(BSSaveDataSystemUtility::SaveDataEntry & aEntry);
    void SetMostRecentlyAccessedSaveDataEntryName(const char * apEntryName);
    BSSaveDataSystemUtility::RESULT QSaveResult() { return eSaveResult; }
    BSSaveDataSystemUtility::RESULT QLoadResult() { return eLoadResult; }
    BSSaveDataSystemUtility::RESULT_FAILED_REASON QResultFailedReason();
    void SetSaveDataEventCallback(void (*apCallback)(BSSaveDataSystemUtility::SAVE_DATA_EVENT)) { pSaveDataEventCallback = apCallback; }
    void SetDeleteCompleteCallback(void (*apDeleteCompleteCallback)(BSSaveDataSystemUtility::RESULT)) {
        pDeleteCompleteCallback = apDeleteCompleteCallback;
    }
protected:
    BSSaveDataSystemUtility();
    void (*pSaveDataEventCallback)(BSSaveDataSystemUtility::SAVE_DATA_EVENT);  // 0x8
    bool bIsActive;  // 0x10
    unsigned __int64 FilterID;  // 0x18
    BSSaveDataSystemUtilityFile * pSaveDataFile;  // 0x20
    BSSaveDataSystemUtility::SaveDataEntry MostRecentEntry;  // 0x28
    BSSaveDataSystemUtility::OPERATION eCurrentOperation;  // 0x250
    BSSaveDataSystemUtility::RESULT eSaveResult;  // 0x254
    BSSaveDataSystemUtility::RESULT eLoadResult;  // 0x258
    BSSaveDataSystemUtility::RESULT eDeleteResult;  // 0x25c
    BSSaveDataSystemUtility::RESULT_FAILED_REASON eResultFailedReason;  // 0x260
    unsigned int uiInsufficientSpaceFileSize;  // 0x264
    void (*pDeleteCompleteCallback)(BSSaveDataSystemUtility::RESULT);  // 0x268
    unsigned __int64 (*pfnTranslateFileIDToPlayerIDFunc)(const char *);  // 0x270
    void (*pfnTranslatePlayerIDToPlayerNameSuffixFunc)(unsigned __int64, BSFixedString &);  // 0x278
};
