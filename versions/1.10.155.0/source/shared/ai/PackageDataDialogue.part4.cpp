#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x140722790
// TESDialoguePackageData::TESDialoguePackageData   packagedatadialogue.cpp:56
namespace f4m_1407227a0 {
extern void* const DAT_142cfc260[];

struct TESDialoguePackageDataSrc_1407227a0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint8_t unk08;       
    uint8_t unk09;       
    uint8_t unk0a;       
    uint8_t unk0b;       
    uint32_t unk0c;      
    uint8_t unk10;       
    uint8_t unk11;       
    uint8_t unk12;       
    uint8_t unk13;       
    uint32_t unk14;      
};

// src: RTTI
struct TESDialoguePackageData
{
    void* vfptr;         
    uint32_t unk08;      
    uint32_t unk0c;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint8_t unk20;       
    uint8_t unk21;       
    uint8_t unk22;       
    uint8_t unk23;       
    uint32_t unk24;      
    uint8_t unk28;       
    uint8_t unk29;       
    uint8_t unk2a;       
    uint8_t unk2b;       
    uint32_t unk2c;      
};

TESDialoguePackageData* TESDialoguePackageData_ctor_2(TESDialoguePackageData* self, TESDialoguePackageDataSrc_1407227a0* src)
{
    self->vfptr = (void*)DAT_142cfc260;
    self->unk08 = src->unk00;
    self->unk20 = src->unk08;
    self->unk10 = src->unk04;
    self->unk24 = src->unk0c;
    self->unk18 = 0;
    self->unk21 = src->unk09;
    self->unk28 = src->unk10;
    self->unk2c = src->unk14;
    return self;
}
}   // namespace f4m_1407227a0

// @f4 0x1407229f0
// TESDialoguePackageData::InitItem   packagedatadialogue.cpp:143
namespace f4m_140722a00 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d1468[];
extern unsigned char DAT_1436cb140[];

uint64_t TESDialoguePackageData_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    outputValue1 = value61;
    const uint64_t callResult251 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult251);
    const uint32_t value431 = outputValue1;
    const uint64_t callResult471 = TESForm_GetFormByNumericID(value431);
    const uint64_t callResult791 = RTDynamicCast(callResult471, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1468), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult791;
    return callResult791;
}
}   // namespace f4m_140722a00

// @f4 0x140722a60
// TESDialoguePackageData::SaveGame   packagedatadialogue.cpp:245
namespace f4m_140722a70 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESTopic : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 4
};

// src: PC_PDB_2019 (PDIAL_TRIGGER_TYPE)
enum PDIAL_TRIGGER_TYPE
{
};

// src: PC_PDB_2019 (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    float fFov;                         // 08
    TESTopic* ptopic;                   // 10
    PackageLocation* pTargetLocation;   // 18
    bool bNOHeadtracking;               // 20
    bool bDoNotControlTarget;           // 21
    bool bSpeakerMoveTalk;              // 22
    float fDistanceStartTalking;        // 24
    bool bSayTo;                        // 28
    PDIAL_TRIGGER_TYPE eTriggerType;    // 2c
};

// src: PC_PDB_2019 0x140722a70
void TESDialoguePackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fFov);
    apSaveGameBuffer->Write(bNOHeadtracking);
    apSaveGameBuffer->Write(bDoNotControlTarget);
    apSaveGameBuffer->Write(bSpeakerMoveTalk);
    apSaveGameBuffer->Write(fDistanceStartTalking);
    apSaveGameBuffer->Write(bSayTo);
    apSaveGameBuffer->SaveDataEndian(&eTriggerType, 4, 4, 0);
    apSaveGameBuffer->SaveFormID(ptopic, 0);
    bool bhasLocation = pTargetLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation)
        pTargetLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140722a70
