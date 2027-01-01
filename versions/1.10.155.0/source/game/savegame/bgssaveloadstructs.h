#pragma once
#include "bscore/bssimplelist.h"
#include "game/gameenums.h"
#include "game/savegame/bgschangeflags.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "shared/formcomponents/tesformdef.h"

class BGSChangeFlags;
class BGSFormChanges;
class BGSSaveFormBuffer;
class BSFile;
class TESForm;
struct MiscSaveStat;
struct SavedFormData;

struct BGSNumericIDIndex {
    BGSNumericIDIndex();
    unsigned int GetNumericID();
    void SetNumericID(unsigned int aiNumericID);
    bool IsZero();
    unsigned char cData1;  // 0x0
    unsigned char cData2;  // 0x1
    unsigned char cData3;  // 0x2
};

struct BGSSaveLoadFormInfo {
    BGSSaveLoadFormInfo();
    ENUM_FORM_ID GetFormType();
    void SetFormType(ENUM_FORM_ID aeFormType);
    SIZE_TYPE GetSizeType() const;
    void SetSizeType(SIZE_TYPE aeSizeType);
    static void InitSaveGameFormTypes();
    unsigned char cData;  // 0x0
};

struct BGSSaveLoadFormHeader {
    BGSSaveLoadFormHeader();
    BGSNumericIDIndex FormIDIndex;  // 0x0
    BGSChangeFlags iChangeFlags;  // 0x3
    BGSSaveLoadFormInfo FormInfo;  // 0x7
    unsigned char cVersion;  // 0x8
};

struct SaveGameFormInfo {
    SaveGameFormInfo();
    unsigned int uiFormIDMapOffset;  // 0x0
    unsigned int uiHistoryOffset;  // 0x4
    unsigned int uiInitialGlobalDataOffset;  // 0x8
    unsigned int uiStandardGlobalDataOffset;  // 0xc
    unsigned int uiFormDataOffset;  // 0x10
    unsigned int uiFinalGlobalDataOffset;  // 0x14
    unsigned int uiInitialGlobalFormCount;  // 0x18
    unsigned int uiStandardGlobalFormCount;  // 0x1c
    unsigned int uiFinalGlobalFormCount;  // 0x20
    unsigned int uiFormCount;  // 0x24
    unsigned int uiSecondaryDataSize;  // 0x28
    char ReservedSpace[56];  // 0x2c
};

namespace BGSSaveLoadUtilities {

template <int T>
class ScrapBuffer {
    // TODO ScrapBuffer: DEPENDENT ScrapBuffer(DEPENDENT)
    // TODO ~ScrapBuffer: DEPENDENT ~ScrapBuffer()
    // TODO operator <type>: DEPENDENT * operator <type>()
    // TODO InternalBuffer: its type differs between instantiations, such as ?
    // TODO pBuffer: its type differs between instantiations, such as ?
};

}  // namespace BGSSaveLoadUtilities

struct SavedFormData {
    unsigned int GetTotalCompressedSize();
    unsigned int GetTotalSize();
    void GetFormName(char * apName, unsigned int aiNameSize);
    unsigned int iFormID;  // 0x0
    BGSChangeFlags iChangeFlags;  // 0x4
    unsigned int iSize;  // 0x8
    unsigned int uiCompressedSize;  // 0xc
    unsigned int iOverhead;  // 0x10
    unsigned int iDebugOverhead;  // 0x14
    TESForm * pForm;  // 0x18
    unsigned char cVersion;  // 0x20
    bool bUnloaded;  // 0x21
};

struct MiscSaveStat {
    unsigned int GetTotalSize();
    char pName[260];  // 0x0
    unsigned int iSize;  // 0x104
    unsigned int iDebugOverhead;  // 0x108
};

class BGSSaveLoadStatsMap : public NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData *> *> {
public:
    BGSSaveLoadStatsMap(unsigned int auiOutputStats);
    virtual ~BGSSaveLoadStatsMap();
    static void OutputSaveLoadStats(const char * apSaveFileName, unsigned int auiOutputStats);
    bool CheckOutputStats(SAVE_GAME_DEBUG_FLAGS aeOutputStatFlag);
protected:
    void SetFile(BSFile * apFile);
    void CloseFile();
    void AddForm(unsigned int aiFormID, TESForm * apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize, unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion, bool abUnloaded);
    void AddUnloadedForm(TESForm * apForm, const BGSFormChanges & arChanges);
    void BuildStatsMap();
    void OutputStats();
    void SaveForm(TESForm * apForm, BGSChangeFlags aiChangeFlags, BGSSaveFormBuffer * apSaveFormBuffer);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer & arSaveFormBuffer);
    void WriteFile(const char * apString);
    void AddMiscSaveStat(const char * apName, unsigned int aiSize, unsigned int aiDebugOverhead);
    BSSimpleList<MiscSaveStat *> MiscSaveStats;  // 0x20
    BSFile * pFile;  // 0x30
    unsigned int uiOutputStats;  // 0x38
};
