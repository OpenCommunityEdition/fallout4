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

// @f4 0x140d06420
// BGSLoadFormData::GetForm   bgsloadformbuffer.cpp:56
namespace f4m_140d06430 {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned char m_pad_0000[32];           // +0x00
};

class BGSLoadFormData
{
public:
    TESForm* GetForm();

    unsigned int iFormID;                   // +0x00
    unsigned int uiDataSize;                // +0x04
    unsigned int uiUncompressedSize;        // +0x08
    unsigned char m_pad_000c[4];            // +0x0c
    TESForm* pForm;                         // +0x10
    unsigned char m_pad_0018[8];            // +0x18
    unsigned short usFlags;                 // +0x20
    unsigned char m_pad_0022[6];            // +0x22
};

// src: PC_PDB_2019 0x140d06430
TESForm* BGSLoadFormData::GetForm()
{
    if (!pForm)
    {
        const bool bResolveByID = ((usFlags >> 1) & 1) != 0;
        if (bResolveByID)
            pForm = TESForm::GetFormByNumericID(iFormID);
    }

    return pForm;
}
}   // namespace f4m_140d06430

// @f4 0x140d06460
// BGSLoadFormData::GetReference   bgsloadformbuffer.cpp:66
namespace f4m_140d06470 {
class TESObjectREFR;

class TESForm {
public:
    virtual ~TESForm();
    // vtable slot 0x198 / 8 = 51
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESObjectREFR* AsReference();  // 198

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct BGSChangeFlags {
    unsigned int iFlags;
};

struct BGSSaveLoadFormInfo {
    unsigned char ucInfo;
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSLoadFormData {
public:
    enum Flags { FLAG_FORM_CREATED = 1 << 0, FLAG_FORM_LOADED = 1 << 1 };

    TESObjectREFR* GetReference();

    bool QFlag(unsigned short usFlag) const { return (usFlags & usFlag) != 0; }

    TESForm* GetForm()
    {
        if (!pForm && QFlag(FLAG_FORM_LOADED))
            pForm = TESForm::GetFormByNumericID(iFormID);
        return pForm;
    }

    unsigned int iFormID;               // 00
    unsigned int uiDataSize;            // 04
    unsigned int uiUncompressedSize;    // 08
    TESForm* pForm;                     // 10
    BGSChangeFlags iChangeFlags;        // 18
    BGSChangeFlags iOldChangeFlags;     // 1C
    unsigned short usFlags;             // 20
    BGSSaveLoadFormInfo FormInfo;       // 22
    unsigned char cVersion;             // 23
};

// src: PC_PDB_2019 0x140d06470
TESObjectREFR* BGSLoadFormData::GetReference()
{
    TESForm* form = GetForm();
    return form ? form->AsReference() : 0;
}
}   // namespace f4m_140d06470

// @f4 0x140d064b0
// BGSLoadFormData::GetActor   bgsloadformbuffer.cpp:73
namespace f4m_140d064c0 {
class Actor;

class TESForm {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESForm* GetFormRef();

    unsigned char unk08[0x12];
    unsigned char formType;
};

class BGSLoadFormData {
public:
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    unsigned int iChangeFlags;
    unsigned int iOldChangeFlags;
    unsigned short usFlags;
    bool IsDelayed() const { return ((usFlags >> 1) & 1) != 0; }
    unsigned char FormInfo;
    unsigned char cVersion;

    Actor* GetActor();
};

TESForm* TESForm_GetFormByNumericID(unsigned int formId);

// src: PC_PDB_2019 0x140d064c0
Actor* BGSLoadFormData::GetActor()
{
    bool bDelayed = IsDelayed();
    if (!pForm && bDelayed) {
        pForm = TESForm_GetFormByNumericID(iFormID);
    }
    TESForm* f = 0;
    if (pForm) {
        f = pForm->GetFormRef();
    }
    if (!f) {
        return 0;
    }
    return (f->formType == 0x41) ? reinterpret_cast<Actor*>(f) : 0;
}
}   // namespace f4m_140d064c0
