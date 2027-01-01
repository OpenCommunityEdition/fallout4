#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141bc2bf0
// NiDirectionalLight::CopyMembers   nidirectionallight.cpp:43
namespace f4m_141bc2c00 {
extern "C" void NiLight_CopyMembers(void* self, void* other);

struct Object_141ba84d0 {
    uint8_t unk00[0x170];
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
};

extern "C" void NiDirectionalLight_CopyMembers(Object_141ba84d0* self, Object_141ba84d0* other)
{
    NiLight_CopyMembers(self, other);
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
}
}   // namespace f4m_141bc2c00

// @f4 0x141bc2c40
// NiDirectionalLight::LoadBinary   nidirectionallight.cpp:56
namespace f4m_141bc2c50 {
void NiLight_LoadBinary();

void NiDirectionalLight_LoadBinary(void)
{
    NiLight_LoadBinary();
    return;
}
}   // namespace f4m_141bc2c50

// @f4 0x141bc2c50
// NiDirectionalLight::LinkObject   nidirectionallight.cpp:61
namespace f4m_141bc2c60 {
void NiLight_LinkObject();

void NiDirectionalLight_LinkObject(void)
{
    NiLight_LinkObject();
    return;
}
}   // namespace f4m_141bc2c60

// @f4 0x141bc2c60
// NiDirectionalLight::RegisterStreamables   nidirectionallight.cpp:69
namespace f4m_141bc2c70 {
void NiLight_RegisterStreamables();

void NiDirectionalLight_RegisterStreamables(void)
{
    NiLight_RegisterStreamables();
    return;
}
}   // namespace f4m_141bc2c70

// @f4 0x141bc2c70
// NiDirectionalLight::SaveBinary   nidirectionallight.cpp:77
namespace f4m_141bc2c80 {
void NiLight_SaveBinary();

void NiDirectionalLight_SaveBinary(void)
{
    NiLight_SaveBinary();
    return;
}
}   // namespace f4m_141bc2c80

// @f4 0x141bc2c80
// NiDirectionalLight::IsEqual   nidirectionallight.cpp:82
namespace f4m_141bc2c90 {
void NiLight_IsEqual();

void NiDirectionalLight_IsEqual(void)
{
    NiLight_IsEqual();
    return;
}
}   // namespace f4m_141bc2c90

// @f4 0x141bc2d60
// NiDirectionalLight::NiDirectionalLight   nidirectionallight.cpp:23
namespace f4m_141bc2d70 {
// src: RTTI
struct NiDirectionalLight;

void NiLight_ctor(NiDirectionalLight* light);

extern const char DAT_142e17998;

// src: RTTI
struct NiDirectionalLight {
    const void* vtable;
    uint8_t unk08[0x170 - 0x08];
    uint64_t unk170;
    uint32_t unk178;
    uint8_t unk17c[0x184 - 0x17c];
    uint32_t unk184;
};

NiDirectionalLight* NiDirectionalLight_ctor(NiDirectionalLight* light)
{
    NiLight_ctor(light);
    light->vtable = &DAT_142e17998;
    *(uint64_t*)&light->unk17c[0] = 0;
    light->unk184 = 0;
    light->unk178 = 0;
    light->unk170 = 0x3f800000;
    return light;
}
}   // namespace f4m_141bc2d70

// @f4 0x141bc2db0
// NiDirectionalLight::UpdateWorldData   nidirectionallight.cpp:28
namespace f4m_141bc2dc0 {
// Updates the light's world data as any object does, then copies the first row of its world rotation to +0x170.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiUpdateData;

struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;     // 00
    NiPoint3 translate;   // 30
    float scale;          // 3C
};

// src: RTTI (NiAVObject); world after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void NiAVObject_UpdateWorldData(NiUpdateData* data);   // NiAVObject's UpdateWorldData (src: CommonLibF4 NiAVObject.h, slot 34)

    unsigned char unknown008[0x68];
    NiTransform world;   // 070
};

// src: RTTI (NiDirectionalLight; bases NiLight, NiAVObject); its field is named by its offset
class NiDirectionalLight : public NiAVObject
{
public:
    void NiDirectionalLight_UpdateWorldData(NiUpdateData* data);   // NiDirectionalLight's UpdateWorldData

    unsigned char unknown0B0[0xC0];
    NiPoint3 unknown170;   // 170
};

void NiDirectionalLight::NiDirectionalLight_UpdateWorldData(NiUpdateData* data)
{
    NiAVObject::NiAVObject_UpdateWorldData(data);
    unknown170.x = world.rotate.entry[0][0];
    unknown170.y = world.rotate.entry[0][1];
    unknown170.z = world.rotate.entry[0][2];
}
}   // namespace f4m_141bc2dc0

// @f4 0x141bc2e10
// NiDirectionalLight::`scalar deleting destructor'
namespace f4m_141bc2e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiDirectionalLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bc2e20

// @f4 0x141bc2e70
// NiDirectionalLight::GetRTTI   nidirectionallight.h:26
namespace f4m_141bc2e80 {
struct NiRTTI;
extern const NiRTTI NiDirectionalLight_ms_RTTI;

class NiDirectionalLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDirectionalLight::GetRTTI() const
{
    return &NiDirectionalLight_ms_RTTI;
}
}   // namespace f4m_141bc2e80

// @f4 0x142aef500
// `dynamic initializer for 'NiDirectionalLight::ms_RTTI''   nidirectionallight.cpp:19
namespace f4m_142aef510 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDirectionalLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDirectionalLight type by name.  src: STRING "NiDirectionalLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiDirectionalLight_ms_RTTI, "NiDirectionalLight", &NiLight_ms_RTTI);
}
}   // namespace f4m_142aef510
