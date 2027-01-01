#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d06360
// BGSLoadFormData::LoadHeader   bgsloadformbuffer.cpp:26
namespace f4m_140d06370 {
// Size encoding a save game loader passes along with a size field.  // src: reasoned
enum SIZE_TYPE
{
    SIZE_TYPE_NONE = 0,
    SIZE_TYPE_DATA = 1,
    SIZE_TYPE_UNCOMPRESSED = 2
};

struct BSFile;
struct TESForm;

// src: PDB 1.10.155
class BGSSaveLoadFile
{
public:
    char pSaveFileName[260];
    BSFile* pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;

    unsigned __int64 Read(void* pvData, unsigned __int64 uiSize);
};

// src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned __int8 cData1;
    unsigned __int8 cData2;
    unsigned __int8 cData3;

    unsigned int GetNumericID();
};

// src: PDB 1.10.155
struct BGSChangeFlags
{
    int iFlags;
};

// src: PDB 1.10.155
struct BGSSaveLoadFormInfo
{
    unsigned __int8 cData;
};

// src: PDB 1.10.155
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader
{
    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned __int8 cVersion;
};
#pragma pack(pop)

// src: PDB 1.10.155
struct BGSLoadFormData
{
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned __int16 usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned __int8 cVersion;

    void LoadHeader(BGSSaveLoadFile* apFile);  // src: PC_PDB_2019 0x140d06370
};

// src: PDB 1.10.155
unsigned int LoadGameSizeFromFile(BGSSaveLoadFile* apFile, unsigned int& auiSize, SIZE_TYPE aeSizeType);

void BGSLoadFormData::LoadHeader(BGSSaveLoadFile* apFile)
{
    BGSSaveLoadFormHeader header;
    header.FormIDIndex.cData1 = 0;
    header.FormIDIndex.cData2 = 0;
    header.FormIDIndex.cData3 = 0;
    header.iChangeFlags.iFlags = 0;
    header.FormInfo.cData = 0;
    header.cVersion = 0;

    apFile->Read(&header, sizeof(header));

    unsigned int numericID = header.FormIDIndex.GetNumericID();
    unsigned __int8 ucVersion = header.cVersion;
    cVersion = ucVersion;
    iFormID = numericID;
    iChangeFlags = header.iChangeFlags;
    FormInfo = header.FormInfo;
    unsigned int cData = header.FormInfo.cData;

    SIZE_TYPE sizeType = (SIZE_TYPE)(cData >> 6);
    LoadGameSizeFromFile(apFile, uiDataSize, sizeType);
    LoadGameSizeFromFile(apFile, uiUncompressedSize, sizeType);
}
}   // namespace f4m_140d06370

// @f4 0x140d06400
// BGSLoadFormData::SkipData   bgsloadformbuffer.cpp:46
namespace f4m_140d06410 {
void BGSSaveLoadFile_SeekCurrent(void* target, int32_t delta);

// Reasoned: applies the difference between the current value (0x04) and a reference value, when there is one.
struct FUN_140d06410_Object
{
    void BGSLoadFormData_SkipData(void* target, int32_t reference) const;

    uint32_t unk00;
    int32_t  value; // 0x04
};

void FUN_140d06410_Object::BGSLoadFormData_SkipData(void* target, int32_t reference) const
{
    int32_t delta = value - reference;
    if (delta)
        BGSSaveLoadFile_SeekCurrent(target, delta);
}
}   // namespace f4m_140d06410
