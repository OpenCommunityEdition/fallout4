#pragma once
#include "bscore/bssimplelist.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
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
    BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}
    unsigned int GetNumericID();
    void SetNumericID(unsigned int aiNumericID);
    bool IsZero() { return cData1 == 0 && cData2 == 0 && cData3 == 0; }

    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

struct BGSSaveLoadFormInfo {
    BGSSaveLoadFormInfo() : cData(0) {}
    ENUM_FORM_ID GetFormType();
    void SetFormType(ENUM_FORM_ID aeFormType);
    SIZE_TYPE GetSizeType() const { return static_cast<SIZE_TYPE>(cData >> 6); }
    void SetSizeType(SIZE_TYPE aeSizeType) { cData = (cData &0x3F) | (aeSizeType << 6); }
    static void InitSaveGameFormTypes();
    unsigned char cData;
};

// As it is in the file.
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    BGSSaveLoadFormHeader() : cVersion(0) {}

    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

struct SaveGameFormInfo {
    SaveGameFormInfo() { memset(this, 0, sizeof(SaveGameFormInfo)); }

    unsigned int uiFormIDMapOffset;
    unsigned int uiHistoryOffset;
    unsigned int uiInitialGlobalDataOffset;
    unsigned int uiStandardGlobalDataOffset;
    unsigned int uiFormDataOffset;
    unsigned int uiFinalGlobalDataOffset;
    unsigned int uiInitialGlobalFormCount;
    unsigned int uiStandardGlobalFormCount;
    unsigned int uiFinalGlobalFormCount;
    unsigned int uiFormCount;
    unsigned int uiSecondaryDataSize;
    char ReservedSpace[56];
};

namespace BGSSaveLoadUtilities {

// A buffer on the stack, or on the scrap heap when it has to be larger than that.
template <int INTERNAL_SIZE>
class ScrapBuffer {
public:
    ScrapBuffer(unsigned int auiSize) {
        if (auiSize > INTERNAL_SIZE)
            pBuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 8));
        else
            pBuffer = InternalBuffer;
    }

    ~ScrapBuffer() {
        if (pBuffer != InternalBuffer)
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
    }

    operator char *() { return pBuffer; }

private:
    char InternalBuffer[INTERNAL_SIZE];
    char *pBuffer;
};

}  // namespace BGSSaveLoadUtilities

struct SavedFormData {
    unsigned int GetTotalCompressedSize() { return uiCompressedSize + iOverhead + iDebugOverhead; }
    unsigned int GetTotalSize() { return iSize + iOverhead + iDebugOverhead; }
    void GetFormName(char *apName, unsigned int aiNameSize);
    unsigned int iFormID;
    BGSChangeFlags iChangeFlags;
    unsigned int iSize;
    unsigned int uiCompressedSize;
    unsigned int iOverhead;
    unsigned int iDebugOverhead;
    TESForm *pForm;
    unsigned char cVersion;
    bool bUnloaded;
};

struct MiscSaveStat {
    unsigned int GetTotalSize() { return iSize + iDebugOverhead; }

    char pName[260];
    unsigned int iSize;
    unsigned int iDebugOverhead;
};

class BGSSaveLoadStatsMap : public NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData *> *> {
public:
    BGSSaveLoadStatsMap(unsigned int auiOutputStats);
    virtual ~BGSSaveLoadStatsMap();
    static void OutputSaveLoadStats(const char *apSaveFileName, unsigned int auiOutputStats);
    bool CheckOutputStats(SAVE_GAME_DEBUG_FLAGS aeOutputStatFlag) { return (uiOutputStats & aeOutputStatFlag) != 0; }

protected:
    void SetFile(BSFile *apFile) { pFile = apFile; }
    void CloseFile();
    void AddForm(unsigned int aiFormID, TESForm *apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize,
                 unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion,
                 bool abUnloaded);
    void AddUnloadedForm(TESForm *apForm, const BGSFormChanges &arChanges);
    void BuildStatsMap();
    void OutputStats();
    void SaveForm(TESForm *apForm, BGSChangeFlags aiChangeFlags, BGSSaveFormBuffer *apSaveFormBuffer);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer &arSaveFormBuffer);
    void WriteFile(const char *apString);
    void AddMiscSaveStat(const char *apName, unsigned int aiSize, unsigned int aiDebugOverhead);
    BSSimpleList<MiscSaveStat *> MiscSaveStats;
    BSFile *pFile;
    unsigned int uiOutputStats;
};

#pragma pack(pop)
