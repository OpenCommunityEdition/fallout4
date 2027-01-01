#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x1428c5e20
// BSEffectShaderPropertyFloatController::Update   bseffectshaderpropertyfloatcontroller.cpp:141
namespace f4m_1428c5e30 {
// src: RTTI (BSEffectShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the effect shader
// material's float slot picked by the controlled variable.

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderPropertyVtbl
{
    void* slots0[50];
    void (*SetAlpha)(BSEffectShaderProperty* self, float value); // +0x190
};

struct BSEffectShaderMaterial
{
    float values[1];    // float fields, indexed by dword
};

struct BSEffectShaderProperty
{
    BSEffectShaderPropertyVtbl* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t DAT_146721cc4;
extern uint32_t DAT_146721cc8;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyFloatController* self, float time);

void BSEffectShaderPropertyFloatController::Update(NiUpdateData& data)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = NiInterpController_INVALID_TIME;
    }
    else if (NiTimeController_DontDoUpdate(this, data.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    float value;
    if (interp && interp->vtbl->Update(interp, scaledTime, target, &value))
    {
        uint32_t var = variable;
        if (var == 5)
        {
            target->vtbl->SetAlpha(target, value);
        }
        else
        {
            float v = value;
            size_t slot;
            if (var >= 6)
            {
                slot = (size_t)BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((DAT_146721cc8 ^ DAT_146721cc4) * 2);
            }
            else
            {
                if (var == 1 || var == 2)
                    v = cosf(v * 0.017453292f);
                slot = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var];
            }
            target->material->values[slot] = v;
        }
    }
}
}   // namespace f4m_1428c5e30

// @f4 0x1428c5ff0
// BSEffectShaderPropertyFloatController::GetTargetFloatValue   bseffectshaderpropertyfloatcontroller.cpp:132
namespace f4m_1428c6000 {
extern unsigned char BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];

uint32_t BSEffectShaderPropertyFloatController_GetTargetFloatValue(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x50);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BSEffectShaderPropertyFloatController_uiFloatOffsetTableA) + (static_cast<uint64_t>(value1) * 4));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + (static_cast<uint64_t>(value2) * 4));
    *reinterpret_cast<uint32_t*>(arg2) = value5;
    return value5;
}
}   // namespace f4m_1428c6000

// @f4 0x1428c60d0
// BSEffectShaderPropertyFloatController::GetCtlrID   bseffectshaderpropertyfloatcontroller.h:75
namespace f4m_1428c60e0 {
extern void* DAT_1438cb230[];
struct Object_1428c60e0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb230.
void* BSEffectShaderPropertyFloatController_GetCtlrID(Object_1428c60e0* object)
{
    return DAT_1438cb230[object->kind];
}
}   // namespace f4m_1428c60e0

// @f4 0x1428c60f0
// BSEffectShaderPropertyFloatController::QTarget   bseffectshaderpropertyfloatcontroller.h:118
namespace f4m_1428c6100 {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
struct Inner_1428c6100 {
    char pad00[0x58];
    uint32_t* base;  // 58
};
struct Object_1428c6100 {
    char pad00[0x38];
    Inner_1428c6100* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 32-bit element the table at 0x1467332a0 gives for the kind.
uint32_t* BSEffectShaderPropertyFloatController_QTarget(Object_1428c6100* object)
{
    uint32_t index = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[object->kind];
    return &object->inner->base[index];
}
}   // namespace f4m_1428c6100

// @f4 0x142b4fbd0
// `dynamic initializer for 'BSEffectShaderPropertyFloatController::ms_RTTI''   bseffectshaderpropertyfloatcontroller.cpp:22
namespace f4m_142b4fbe0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyFloatController type by name.  src: STRING "BSEffectShaderPropertyFloatController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyFloatController_ms_RTTI, "BSEffectShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fbe0
