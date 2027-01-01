#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfe9d0
// BSLagBoneController::LoadBinary   bslagbonecontroller.cpp:84
namespace f4m_141cfe9e0 {
extern const float DAT_142e34af8;
extern __declspec(thread) uint32_t etMemContextS;

class NiStream;

class NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);
    uint8_t pad8[0x40];
};

class NiBinaryStream
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

struct NiStreamLocal
{
    uint8_t pad0[0x398];
    NiBinaryStream* stream;
};

class BSLagBoneController : public NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);

    uint8_t pad48[0x1c];
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe9e0
void BSLagBoneController::LoadBinary(NiStream& arStream)
{
    struct SavedContext { uint32_t previousState; };
    SavedContext saved;
    saved.previousState = etMemContextS;
    etMemContextS = 0x74;

    NiTimeController::LoadBinary(arStream);

    NiBinaryStream* stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fLinVelocity, 4);

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fRotVelocity, 4);

    float minimum = DAT_142e34af8;
    fRotVelocity = fRotVelocity > minimum ? minimum : fRotVelocity;

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fMaxDistance, 4);

    etMemContextS = saved.previousState;
}
}   // namespace f4m_141cfe9e0

// @f4 0x142af59d0
// `dynamic initializer for 'BSLagBoneController::ms_RTTI''   bslagbonecontroller.cpp:23
namespace f4m_142af59e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLagBoneController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLagBoneController type by name.  src: STRING "BSLagBoneController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLagBoneController_ms_RTTI, "BSLagBoneController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af59e0
