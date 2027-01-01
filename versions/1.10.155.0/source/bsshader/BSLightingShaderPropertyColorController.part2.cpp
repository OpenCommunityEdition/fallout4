#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x1428c5770
// BSLightingShaderPropertyColorController::Update   bslightingshaderpropertycolorcontroller.cpp:141
namespace f4m_1428c5780 {
// src: RTTI (BSLightingShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator and writes the color either to the property's
// emit color or into the lighting shader material at the variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial
{
    uint8_t bytes[1];
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x58];
    NiColor* emitColor;                   // +0xb8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyColorController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSLightingShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSLightingShaderPropertyColorController* self, float time);

void BSLightingShaderPropertyColorController::Update(NiUpdateData& data)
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
    if (!interp)
        return;
    NiColor color;
    if (interp->vtbl->Update(interp, scaledTime, target, &color))
    {
        uint32_t var = variable;
        if (var == 1)
        {
            *target->emitColor = color;
        }
        else
        {
            uint32_t offset = BSLightingShaderPropertyColorController_uiOffsetTableA[var];
            *(NiColor*)&target->material->bytes[offset] = color;
        }
    }
}
}   // namespace f4m_1428c5780

// @f4 0x1428c58e0
// BSLightingShaderPropertyColorController::GetTargetPoint3Value   bslightingshaderpropertycolorcontroller.cpp:132
namespace f4m_1428c58f0 {
struct ShaderColor_1428c58f0 {
    float red;
    float green;
    float blue;
};

extern const uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];

struct LightingShaderProperty_1428c58f0 {
    char unknown[0x58];
    const unsigned char* material;
};

struct BSLightingShaderPropertyColorController {
    char unknown0[0x38];
    const LightingShaderProperty_1428c58f0* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void BSLightingShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c58f0& color) const;
};

void BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c58f0& color) const
{
    const uint32_t offset = BSLightingShaderPropertyColorController_uiOffsetTableA[colorIndex];
    const ShaderColor_1428c58f0& source = *reinterpret_cast<const ShaderColor_1428c58f0*>(property->material + offset);
    color.red = source.red;
    color.green = source.green;
    color.blue = source.blue;
}
}   // namespace f4m_1428c58f0

// @f4 0x1428c5ab0
// BSLightingShaderPropertyColorController::GetCtlrID   bslightingshaderpropertycolorcontroller.h:63
namespace f4m_1428c5ac0 {
extern void* DAT_1438cb1a0[];
struct Object_1428c5ac0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb1a0.
void* BSLightingShaderPropertyColorController_GetCtlrID(Object_1428c5ac0* object)
{
    return DAT_1438cb1a0[object->kind];
}
}   // namespace f4m_1428c5ac0

// @f4 0x1428c5ad0
// BSLightingShaderPropertyColorController::QTarget   bslightingshaderpropertycolorcontroller.h:106
namespace f4m_1428c5ae0 {
extern uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];
struct Inner_1428c5ae0 {
    char pad00[0x58];
    char* base;  // 58
};
struct Object_1428c5ae0 {
    char pad00[0x38];
    Inner_1428c5ae0* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's base (+0x58) plus the offset the table at 0x146733288 gives for the kind.
char* BSLightingShaderPropertyColorController_QTarget(Object_1428c5ae0* object)
{
    return object->inner->base + BSLightingShaderPropertyColorController_uiOffsetTableA[object->kind];
}
}   // namespace f4m_1428c5ae0

// @f4 0x142b4fbb0
// `dynamic initializer for 'BSLightingShaderPropertyColorController::ms_RTTI''   bslightingshaderpropertycolorcontroller.cpp:22
namespace f4m_142b4fbc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyColorController type by name.  src: STRING "BSLightingShaderPropertyColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyColorController_ms_RTTI, "BSLightingShaderPropertyColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142b4fbc0
