#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <pshpack1.h>
#include <poppack.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include <ctype.h>
#include "NiObject.h"
#include <cstdint>
#include <Windows.h>
#include <type_traits>
#include <float.h>

// @f4 0x1400b9ee0
// ExtraLinkedRef::LinkedRef::IsTransient   extradataobjects.cpp:2036
namespace f4m_1400b9ee0 {
extern void* DAT_1458df790;
extern void* DAT_1458df6b0;

struct Obj { void* ptr; };

bool ExtraLinkedRef_LinkedRef_IsTransient(Obj* self) {
    void* p = self->ptr;
    void* a = DAT_1458df790;
    void* b = DAT_1458df6b0;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace f4m_1400b9ee0

// @f4 0x1400bd210
// ExtraCreatureAwakeSound::LoadGame   extradataobjects.cpp:3065
namespace f4m_1400bd210 {
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t alignment);

struct Object_1400bd210
{
    void ExtraCreatureAwakeSound_LoadGame(void* stream);

    char pad0[0x24];
    uint32_t first;     // 0x24
    uint32_t second;    // 0x28
};

void Object_1400bd210::ExtraCreatureAwakeSound_LoadGame(void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &first, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &second, 4, 4);
}
}   // namespace f4m_1400bd210

// @f4 0x1400bdcb0
// ExtraPatrolRefData::Clear   extradataobjects.cpp:5109
namespace f4m_1400bdcb0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c4bdf0[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

extern "C" void PatrolRefData_dtor(void*);
struct S { char pad[0x18]; void* field18; };
void ExtraPatrolRefData_Clear(S* self)
{
    void* p = self->field18;
    if (p) {
        PatrolRefData_dtor(p);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    }
    self->field18 = nullptr;
}
}   // namespace f4m_1400bdcb0

// @f4 0x1400c3780
// ExtraRefrPath::LoadGame   extradataobjects.cpp:5139
namespace f4m_1400c3780 {
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

enum PATH_TYPE  // src: PDB 1.10.155
{
    PATH_TYPE_Path = 0,
    PATH_TYPE_Rotate = 1
};

struct ExtraRefrPath  // src: PDB 1.10.155
{
    unsigned char base[0x18];  // BSExtraData
    NiPoint3 StartPos;         // src: PDB 1.10.155
    NiPoint3 StartTangent;     // src: PDB 1.10.155
    NiPoint3 StartEuler;       // src: PDB 1.10.155
    NiPoint3 GoalPos;          // src: PDB 1.10.155
    NiPoint3 GoalTangent;      // src: PDB 1.10.155
    NiPoint3 GoalEuler;        // src: PDB 1.10.155
    float fSpeed;              // src: PDB 1.10.155
    float fMaxRotSpeed;        // src: PDB 1.10.155
    float fCurrentParameter;   // src: PDB 1.10.155
    PATH_TYPE eType;           // src: PDB 1.10.155

    void LoadGame(void* apLoadGameBuffer);
};

// ExtraRefrPath::LoadGame  // src: PDB 1.10.155
// Restores the reference path from a save-game buffer.
void ExtraRefrPath::LoadGame(void* apLoadGameBuffer)
{
    ExtraRefrPath* apThis = this;
    unsigned int itype;

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartPos, sizeof(apThis->StartPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartTangent, sizeof(apThis->StartTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartEuler, sizeof(apThis->StartEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalPos, sizeof(apThis->GoalPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalTangent, sizeof(apThis->GoalTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalEuler, sizeof(apThis->GoalEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fSpeed, sizeof(apThis->fSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fMaxRotSpeed, sizeof(apThis->fMaxRotSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentParameter, sizeof(apThis->fCurrentParameter), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &itype, sizeof(itype), sizeof(float));
    apThis->eType = (PATH_TYPE)itype;
}
}   // namespace f4m_1400c3780

// @f4 0x1400c4150
// ExtraGroupConstraint::LoadGame   extradataobjects.cpp:5408
namespace f4m_1400c4150 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID_2(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadStringA(uint64_t, uint64_t);

uint64_t ExtraGroupConstraint_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x18, 4, 4);
    BGSLoadGameBuffer_LoadFormID_2(arg2, arg1 + 0x1c);
    BGSLoadGameBuffer_LoadStringA(arg2, arg1 + 0x20);
    BGSLoadGameBuffer_LoadStringA(arg2, arg1 + 0x28);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x30, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x3c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x48, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x4c, 4, 4);
}
}   // namespace f4m_1400c4150

// @f4 0x1400c5dc0
// ExtraPowerArmor::LoadGame   extradataobjects.cpp:5269
namespace f4m_1400c5dc0 {
struct Actor;
struct SavedFormState
{
    uint32_t formId;
};

struct SaveReader
{
    virtual void Close();
    virtual uint8_t GetVersion();

    const void* data;
    uint64_t unknown10;
    uint64_t unknown18;
    uint32_t formatFlags;
    uint32_t position;
    SavedFormState formState;
};

struct ReferenceState
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t referenceHandle;
    uint64_t unknown20;
    uint8_t mode;
    bool loaded;
};

Actor* BGSLoadFormData_GetActor(SavedFormState* state);
bool BGSLoadGameBuffer_LoadFormID_2(SaveReader* reader, uint32_t* handle);
void BGSLoadGameBuffer_LoadDataEndian(SaveReader* reader, void* destination, uint32_t length, uint32_t count);
void PowerArmor_LoadGame(Actor* actor);

void ExtraPowerArmor_LoadGame(ReferenceState* state, SaveReader* reader)
{
    Actor* actor = BGSLoadFormData_GetActor(&reader->formState);
    BGSLoadGameBuffer_LoadFormID_2(reader, &state->referenceHandle);
    BGSLoadGameBuffer_LoadDataEndian(reader, &state->mode, 1, 1);
    if (reader->GetVersion() >= 0x10 && reader->GetVersion() < 0x3d)
    {
        uint8_t legacyMode;
        BGSLoadGameBuffer_LoadDataEndian(reader, &legacyMode, 1, 1);
    }
    state->loaded = true;
    if (actor && state->mode == 2)
    {
        PowerArmor_LoadGame(actor);
    }
}
}   // namespace f4m_1400c5dc0

// @f4 0x1400c6290
// ExtraRadioReceiver::LoadGame   extradataobjects.cpp:5974
namespace f4m_1400c6290 {
class BGSSoundOutput : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Read buffer: data pointer at +0x08, read offset at +0x24.
struct SaveLoadBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* destination, uint32_t size, uint32_t elementSize);
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);
};

struct SoundOutputState
{
    void* unk00;
    void* unk08;
    void* unk10;
    BGSSoundOutput* output;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;

    void ExtraRadioReceiver_LoadGame(SaveLoadBuffer* buffer);
};

// Reads two dwords and a byte, then the output form id, resolved to a BGSSoundOutput.
void SoundOutputState::ExtraRadioReceiver_LoadGame(SaveLoadBuffer* buffer)
{
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unk20, 4, 4);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unk24, 4, 4);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unk28, 1, 1);
    uint32_t formID = 0;
    buffer->BGSLoadGameBuffer_LoadFormID(formID);
    output = dynamic_cast<BGSSoundOutput*>(TESForm_GetFormByNumericID(formID));
}
}   // namespace f4m_1400c6290

// @f4 0x1400d56e0
// BGSAnimationSequencer::`scalar deleting destructor'
namespace f4m_1400d56e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAnimationSequencer_dtor(void* object);

void* BGSAnimationSequencer_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSAnimationSequencer_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d56e0

// @f4 0x1400d5b90
// ExtraAnimationSequencer::`scalar deleting destructor'
namespace f4m_1400d5b90 {
class ExtraAnimationSequencer {
public:
    void* ExtraAnimationSequencer_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimationSequencer_dtor(void* object);

void* ExtraAnimationSequencer::ExtraAnimationSequencer_scalar_deleting_destructor(unsigned int flags)
{
    ExtraAnimationSequencer_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5b90

// @f4 0x1400d6ca0
// ExtraMapMarker::`scalar deleting destructor'
namespace f4m_1400d6ca0 {
class ExtraMapMarker {
public:
    void* ExtraMapMarker_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraMapMarker_dtor(void* object);

void* ExtraMapMarker::ExtraMapMarker_scalar_deleting_destructor(unsigned int flags)
{
    ExtraMapMarker_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6ca0

// @f4 0x1400d7bb0
// PatrolRefData::`scalar deleting destructor'
namespace f4m_1400d7bb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void PatrolRefData_dtor(void* object);

void* PatrolRefData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    PatrolRefData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7bb0

// @f4 0x1400d7c10
// RagDollData::`scalar deleting destructor'
namespace f4m_1400d7c10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void RagDollData_dtor(void* object);

void* RagDollData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    RagDollData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7c10
