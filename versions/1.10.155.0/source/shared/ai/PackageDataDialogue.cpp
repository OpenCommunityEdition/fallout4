#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x140722750
// TESDialoguePackageData::TESDialoguePackageData   packagedatadialogue.cpp:43
namespace f4m_140722760 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x2];
	unsigned int u24;
	unsigned char u28;
	char pad29[0x3];
	unsigned int u2c;
};
extern void* DAT_142cfc260[];

Object* TESDialoguePackageData_ctor(Object* apThis)
{
	apThis->u8 = 0x42c80000;
	apThis->pVtable = DAT_142cfc260;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_140722760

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

// @f4 0x1407227e0
// TESDialoguePackageData::~TESDialoguePackageData   packagedatadialogue.cpp:70
namespace f4m_1407227f0 {
extern "C" void* DAT_142cfc260;
extern "C" void* DAT_142cfc048;

struct TESDialoguePackageData_1407227f0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void TESDialoguePackageData_dtor(TESDialoguePackageData_1407227f0* self)
{
    self->vtable = &DAT_142cfc260;
    void* p = self->unk18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142cfc048;
}
}   // namespace f4m_1407227f0

// @f4 0x140722820
// TESDialoguePackageData::Copy   packagedatadialogue.cpp:76
namespace f4m_140722830 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    Object3* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_143743128[];
extern unsigned char DAT_143743250[];
extern unsigned char DAT_1438cc980[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void TESDialoguePackageData_Copy(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(RTDynamicCast(apArg2, 0, DAT_143743128, DAT_143743250, 0));
    void* value10 = 0;
    if (result != 0)
    {
        apArg1->m8 = result->m8;
        apArg1->m24 = result->m24;
        apArg1->m20 = result->m20;
        if (apArg1->m18 != 0)
        {
            apArg1->m18->vf0(0 + 1);
            apArg1->m18 = 0;
        }
        void* value9 = 0;
        if (result->m18 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value7 = result5;
            }
            apArg1->m18 = (Object3*)value7;
            PackageLocation_Copy(value7, result->m18, 0);
            value9 = value7;
        }
        apArg1->m10 = result->m10;
        apArg1->m21 = result->m21;
        apArg1->m28 = result->m28;
        apArg1->m2c = result->m2c;
        value10 = value9;
    }
}
}   // namespace f4m_140722830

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

// @f4 0x140722d60
// TESDialoguePackageData::`scalar deleting destructor'
namespace f4m_140722d70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct DialogueCondition
{
    virtual ~DialogueCondition() throw();
};

class TESPackageData
{
public:
    virtual ~TESPackageData() throw() {}
    void* package;
    void* location;
};

class TESDialoguePackageData : public TESPackageData
{
public:
    virtual __forceinline ~TESDialoguePackageData() throw()
    {
        delete condition;
    }

    TESDialoguePackageData* TESDialoguePackageData_scalar_deleting_destructor(uint32_t flags);
    DialogueCondition* condition;
};

TESDialoguePackageData* TESDialoguePackageData::TESDialoguePackageData_scalar_deleting_destructor(uint32_t flags)
{
    this->TESDialoguePackageData::~TESDialoguePackageData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_140722d70
