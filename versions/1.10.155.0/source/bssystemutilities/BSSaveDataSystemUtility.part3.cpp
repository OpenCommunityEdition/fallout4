#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292c200
// BSSaveDataSystemUtility::GetMostRecentlyAccessedSaveDataEntry   bssavedatasystemutility.cpp:95
namespace f4m_14292c210 {
struct Object_14292c210 {
    char pad00[0x28];
    char name[0x104];  // 28
};

// Copies the name into out (MAX_PATH bytes); false when it is empty.
bool BSSaveDataSystemUtility_GetMostRecentlyAccessedSaveDataEntry(Object_14292c210* object, char* out)
{
    if (strlen(object->name)) {
        strcpy_s(out, 0x104, object->name);
        return true;
    }
    return false;
}
}   // namespace f4m_14292c210

// @f4 0x14292c260
// BSSaveDataSystemUtility::BSSaveDataSystemUtility   bssavedatasystemutility.cpp:25
namespace f4m_14292c270 {
struct FileTime { uint32_t dwLowDateTime; uint32_t dwHighDateTime; };
template <int N> struct FixedLengthMemoryManagementPol { char storage[N]; };
template <int N> struct BSStaticStringT : FixedLengthMemoryManagementPol<N> {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
};
class BSSaveDataSystemUtilityFile;
class BSSaveDataSystemUtility {
public:
    struct SaveDataEntry {
        char cName[260];
        FileTime LastModifiedTime;
        bool NeedsSynchronization;
        BSStaticStringT<260> Metadata;
        SaveDataEntry() : NeedsSynchronization(false) {
            cName[0] = 0;
            memset(&LastModifiedTime, 0, sizeof(LastModifiedTime));
        }
    };
    virtual ~BSSaveDataSystemUtility();
    void* pSaveDataEventCallback;
    bool bIsActive;
    uint64_t FilterID;
    BSSaveDataSystemUtilityFile* pSaveDataFile;
    SaveDataEntry MostRecentEntry;
    int eCurrentOperation;
    int eSaveResult;
    int eLoadResult;
    int eDeleteResult;
    int eResultFailedReason;
    unsigned int uiInsufficientSpaceFileSize;
    void* pDeleteCompleteCallback;
    void* pfnTranslateFileIDToPlayerIDFunc;
    void* pfnTranslatePlayerIDToPlayerNameSuffixFunc;
    BSSaveDataSystemUtility();
};

// src: PC_PDB_2019 0x14292c270
BSSaveDataSystemUtility::BSSaveDataSystemUtility()
    : pSaveDataEventCallback(0), bIsActive(false), FilterID(0), pSaveDataFile(0),
      eCurrentOperation(0), pDeleteCompleteCallback(0)
{}
}   // namespace f4m_14292c270

// @f4 0x14292c440
// BSSaveDataSystemUtility::SaveDataEntry::SetName   bssavedatasystemutility.h:119
namespace f4m_14292c450 {
// Copies text into a MAX_PATH (260) character buffer.
void BSSaveDataSystemUtility_SaveDataEntry_SetName(char* buffer, const char* text)
{
    strcpy_s(buffer, 0x104, text);
}
}   // namespace f4m_14292c450
