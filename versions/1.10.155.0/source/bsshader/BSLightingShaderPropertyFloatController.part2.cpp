#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c4a10
// BSLightingShaderPropertyFloatController::Update   bslightingshaderpropertyfloatcontroller.cpp:141
namespace f4m_1428c4a20 {
// src: RTTI (BSLightingShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the lighting shader
// material's float slot picked by the controlled variable. Some variables only
// apply to one material feature type.

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial;

struct BSLightingShaderMaterialVtbl
{
    void* slots0[5];
    uint32_t (*GetFeature)(BSLightingShaderMaterial* self); // +0x28
};

struct BSLightingShaderMaterial
{
    BSLightingShaderMaterialVtbl* vtbl;
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x68];
    float alpha;                          // +0xc8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyFloatController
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
extern uint32_t DAT_146721cc4;
extern uint32_t DAT_146721cc8;
extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSLightingShaderPropertyFloatController* self, float time);

void BSLightingShaderPropertyFloatController::Update(NiUpdateData& data)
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
        if (var == 11)
        {
            target->alpha = value;
            return;
        }
        size_t slot;
        if (var >= 20)
        {
            slot = (size_t)BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((DAT_146721cc8 ^ DAT_146721cc4) * 2);
        }
        else
        {
            uint32_t feature = target->material->vtbl->GetFeature(target->material);
            if (variable == 3 && feature != 7)
                return;
            if (variable - 4 <= 3 && feature != 11)
                return;
            if (variable == 8 && feature != 1)
                return;
            if (variable - 16 <= 3 && feature != 10)
                return;
            slot = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[variable];
        }
        ((float*)target->material)[slot] = value;
    }
}
}   // namespace f4m_1428c4a20

// @f4 0x1428c4ca0
// BSLightingShaderPropertyFloatController::GetTargetFloatValue   bslightingshaderpropertyfloatcontroller.cpp:132
namespace f4m_1428c4cb0 {
// Reads the value a lighting shader property's float controller drives: the controlled variable's float in the
// target property's material, found through the table of each variable's place there.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];   // the index of each controlled float variable among a lighting material's floats

// Private stand-ins until include/ has the types; target after CommonLibF4 NiTimeController.h, the controlled
// variable as the NIF format names it (NifTools nif.xml).
class BSShaderMaterial;

// src: RTTI (BSShaderProperty)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    unsigned char unknown008[0x50];
    BSShaderMaterial* material;
};

// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    void BSLightingShaderPropertyFloatController_GetTargetFloatValue(float& value) const;

    unsigned char unknown008[0x30];
    BSShaderProperty* target;
    unsigned char unknown040[0x10];
    uint32_t controlledVariable;
};

void BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController_GetTargetFloatValue(float& value) const
{
    uint32_t index = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[controlledVariable];
    const float* floats = reinterpret_cast<const float*>(target->material);
    value = floats[index];
}
}   // namespace f4m_1428c4cb0

// @f4 0x1428c4e70
// BSLightingShaderPropertyFloatController::GetCtlrID   bslightingshaderpropertyfloatcontroller.h:88
namespace f4m_1428c4e80 {
// The controller ID of a lighting shader property's float controller: the name of the variable it controls.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern const char* DAT_1438cb000[];   // the controller ID of each controlled float variable

// Private stand-in until include/ has the type; the field as the NIF format names it (NifTools nif.xml).
// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    const char* BSLightingShaderPropertyFloatController_GetCtlrID();

    unsigned char unknown008[0x48];
    uint32_t controlledVariable;
};

const char* BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController_GetCtlrID()
{
    return DAT_1438cb000[controlledVariable];
}
}   // namespace f4m_1428c4e80

// @f4 0x1428c4e90
// BSLightingShaderPropertyFloatController::QTarget   bslightingshaderpropertyfloatcontroller.h:147
namespace f4m_1428c4ea0 {
// A block of float values; the values start at offset 0x58.
struct FloatBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float* values;
};

// The controller that names a block and a value type inside it.
struct FloatController {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    FloatBlock* target;
    void* unk40;
    void* unk48;
    uint32_t type;
};

extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];

// The value of this controller's type inside its target's value block.
float* BSLightingShaderPropertyFloatController_QTarget(FloatController* self)
{
    return self->target->values + BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[self->type];
}
}   // namespace f4m_1428c4ea0

// @f4 0x142b4fb50
// `dynamic initializer for 'BSLightingShaderPropertyFloatController::ms_RTTI''   bslightingshaderpropertyfloatcontroller.cpp:22
namespace f4m_142b4fb60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyFloatController type by name.  src: STRING "BSLightingShaderPropertyFloatController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyFloatController_ms_RTTI, "BSLightingShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fb60
