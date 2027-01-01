#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <malloc.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x140602940
// TESRace::GetWeight   tesrace.cpp:4185
namespace f4m_140602950 {
// One 12-byte slot.  src: reasoned name
struct Slot {
    char unknown000[0xc];
};

// src: reasoned name
struct Object {
    char unknown000[0x188];
    Slot slots[2];

    Slot* TESRace_GetWeight(int index);
};

Slot* TESNPC_QDefaultMorphWeight(Object* object, int index);

// One of the two built-in slots, or the general lookup for other indexes.
Slot* Object::TESRace_GetWeight(int index)
{
    if ((uint32_t)index <= 1)
        return &slots[index];
    return TESNPC_QDefaultMorphWeight(this, index);
}
}   // namespace f4m_140602950

// @f4 0x1406029a0
// TESRace::GetSoundForTag   tesrace.cpp:3847
namespace f4m_1406029b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x380];
    unsigned char m8; // +0x8
};

void BGSSoundTagComponent_LookupTag(void*);

void TESRace_GetSoundForTag(Object* apArg1)
{
    BGSSoundTagComponent_LookupTag(&apArg1->m8);
}
}   // namespace f4m_1406029b0

// @f4 0x140602ad0
// TESRace::SetDefaultVoiceType   tesrace.cpp:389
namespace f4m_140602ae0 {
extern "C" void* BGSVoiceType_QDefaultVoiceType(uint32_t id);

extern "C" void TESRace_SetDefaultVoiceType(void* self, int32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (value == nullptr) {
        void* result = BGSVoiceType_QDefaultVoiceType(static_cast<uint32_t>(index));
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(index) * 8) = result;
    } else {
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(index) * 8) = value;
    }
}
}   // namespace f4m_140602ae0

// @f4 0x140603410
// TESRace::SetDefaultHairColor   tesrace.cpp:1889
namespace f4m_140603420 {
// TESRace::SetDefaultHairColor  // src: PDB 1.10.155

enum SEX : int  // src: PDB 1.10.155
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

struct BGSColorForm;  // src: PDB 1.10.155

struct FaceRelatedData  // src: PDB 1.10.155
{
    char pad00[0x28];
    BGSColorForm* pDefaultHairColor;  // 0x28
    char pad30[0x38];
};
static_assert(sizeof(FaceRelatedData) == 0x68, "FaceRelatedData size");

struct TESRace  // src: PDB 1.10.155
{
    char pad00[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// TESRace::FaceRelatedData::FaceRelatedData  // src: PDB 1.10.155
extern "C" void* TESRace_FaceRelatedData_ctor(void* aThis);

// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* aPool, unsigned int aSize, unsigned int aAlign, bool aZeroed);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// TESRace_SetDefaultHairColor  // src: PDB 1.10.155
extern "C" void TESRace_SetDefaultHairColor(TESRace* this_ptr, SEX aeSex, BGSColorForm* apCol)
{
    if (apCol != nullptr)
    {
        if (this_ptr->pFaceRelatedData[aeSex] == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            FaceRelatedData* v7 = (FaceRelatedData*)MemoryManager_Allocate(DAT_1438cc980, sizeof(FaceRelatedData), 0, false);
            if (v7 != nullptr)
                v7 = (FaceRelatedData*)TESRace_FaceRelatedData_ctor(v7);
            this_ptr->pFaceRelatedData[aeSex] = v7;
        }
    }

    FaceRelatedData* faceData = this_ptr->pFaceRelatedData[aeSex];
    if (faceData != nullptr)
        faceData->pDefaultHairColor = apCol;
}
}   // namespace f4m_140603420

// @f4 0x1406034c0
// TESRace::SetDefaultFaceDetailsTextureSet   tesrace.cpp:1900
namespace f4m_1406034d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct HandlerSlot {
    uint8_t unk00[0x10];
    void* target;
};

HandlerSlot* TESRace_FaceRelatedData_ctor(void* memory);

struct HandlerTable {
    void TESRace_SetDefaultFaceDetailsTextureSet(int32_t index, void* target);

    uint8_t unk000[0x698];
    HandlerSlot* slots[1];
};

// Points slot index at the target, creating the slot on first use.
void HandlerTable::TESRace_SetDefaultFaceDetailsTextureSet(int32_t index, void* target) {
    if (target && !slots[index]) {
        void* memory = GetMemoryManager()->Allocate(0x68, 0, false);
        slots[index] = memory ? TESRace_FaceRelatedData_ctor(memory) : 0;
    }
    HandlerSlot* slot = slots[index];
    if (slot) {
        slot->target = target;
    }
}
}   // namespace f4m_1406034d0

// @f4 0x140605470
// TESRace::GetBodyMorphBoneModifierFilename   tesrace.cpp:3912
namespace f4m_140605480 {
// Stand-in for the form base class; only the editor ID accessor (vtable slot 0x3A) is used here.
struct TESForm
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    // src: modding community
    virtual const char* GetFormEditorID();
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Sex names, "Male" and "Female".
extern const char* sexName[2];

// Builds the bone modifier text file path for this form and the given sex.
// src: reasoned name (formats the "%sBoneModifiers%s.txt" path)
void BuildBoneModifiersPath(TESForm* form, int sex, char* buffer, size_t bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
        form->GetFormEditorID(), sexName[sex]);
}
}   // namespace f4m_140605480

// @f4 0x140605a30
// TESRace::GetBodyMorphBoneBaseScalesFilename   tesrace.cpp:4002
namespace f4m_140605a40 {
enum SEX {};
class TESRace;
namespace BGSCharacterMorph {
enum WeightComponent {};
}
int BSsprintf(char *, unsigned __int64, char const *, ...);
char const * GetBodyMorphName(int);
class TESRace {
public:
    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const;
};

extern uint8_t* sexName;

// src: PC_PDB_2019 0x140605a40
void TESRace::GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeSex;
    uint32_t a2 = (uint32_t)aeComponent;
    char *v1;

    v1 = ((char *)(GetBodyMorphName(a2)));
    BSsprintf(apBuffer, auiBufferSize, (char const *)("Meshes\\Actors\\Character\\CharacterAssets\\%sBoneScales%s%s.txt"), ((*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self)), (&sexName)[(int)a1], v1);
    return;
}
}   // namespace f4m_140605a40

// @f4 0x140606470
// TESRace::GetFacialBoneRegionsFilename   tesrace.cpp:4164
namespace f4m_140606480 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

enum SEX { SEX_MALE, SEX_FEMALE };

extern const char* sexName[];
extern const char DAT_142cbcb50[];

class TESRace {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetEditorID() const;
    void GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const;
};

// src: PC_PDB_2019 0x140606480
void TESRace::GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const
{
    FormatTextBuffer(apBuffer, auiBufferSize, DAT_142cbcb50, GetEditorID(), sexName[aeSex]);
}
}   // namespace f4m_140606480
