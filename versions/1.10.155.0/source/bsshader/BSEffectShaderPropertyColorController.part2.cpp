#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c6310
// BSEffectShaderPropertyColorController::CreateObject   bseffectshaderpropertycolorcontroller.cpp:24
namespace f4m_1428c6320 {
// BSEffectShaderPropertyColorController::CreateObject  // src: PDB 1.10.155
// Creates a color controller through the game's memory manager.

extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char DAT_14309d268[];     // BSEffectShaderPropertyColorController vftable  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                  // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void NiPoint3InterpController_ctor(void* object);                                        // NiPoint3InterpController constructor  // src: PDB 1.10.155

struct BSEffectShaderPropertyColorController // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad[0x48];             // 0x08
    unsigned int uiType;        // 0x50
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x3b; }
};

void* BSEffectShaderPropertyColorController_CreateObject()
{
    Marker marker;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    BSEffectShaderPropertyColorController* object = (BSEffectShaderPropertyColorController*)MemoryManager_Allocate(DAT_1438cc980, 0x58, 0, false);
    if (object != nullptr)
    {
        NiPoint3InterpController_ctor(object);
        object->uiType = 0;
        object->vftable = DAT_14309d268;
        etMemContextS = marker.saved;
        return object;
    }

    etMemContextS = marker.saved;
    return object;
}
}   // namespace f4m_1428c6320

// @f4 0x1428c6400
// BSEffectShaderPropertyColorController::Update   bseffectshaderpropertycolorcontroller.cpp:141
namespace f4m_1428c6410 {
// src: RTTI (BSEffectShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator, clamps negative channels to zero and writes
// the color to the effect material's base color or to the property at the
// variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderMaterial
{
    uint8_t pad0[0x48];
    float baseColorR;   // +0x48
    float baseColorG;   // +0x4c
    float baseColorB;   // +0x50
};

struct BSEffectShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyColorController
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
extern uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyColorController* self, float time);

void BSEffectShaderPropertyColorController::Update(NiUpdateData& data)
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
        if (!(color.r >= 0.0f))
            color.r = 0.0f;
        if (!(color.g >= 0.0f))
            color.g = 0.0f;
        if (!(color.b >= 0.0f))
            color.b = 0.0f;
        uint32_t var = variable;
        if (var == 0)
        {
            BSEffectShaderProperty* prop = target;
            prop->material->baseColorR = color.r;
            prop->material->baseColorG = color.g;
            prop->material->baseColorB = color.b;
        }
        else
        {
            uint32_t offset = BSEffectShaderPropertyColorController_uiOffsetTableA[var];
            *(NiColor*)((uint8_t*)target + offset) = color;
        }
    }
}
}   // namespace f4m_1428c6410

// @f4 0x1428c65c0
// BSEffectShaderPropertyColorController::GetTargetPoint3Value   bseffectshaderpropertycolorcontroller.cpp:132
namespace f4m_1428c65d0 {
struct ShaderColor_1428c65d0 {
    float red;
    float green;
    float blue;
};

extern const uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];

struct BSEffectShaderPropertyColorController {
    char unknown0[0x38];
    const unsigned char* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void BSEffectShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c65d0& color) const;
};

void BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c65d0& color) const
{
    const uint32_t offset = BSEffectShaderPropertyColorController_uiOffsetTableA[colorIndex];
    const ShaderColor_1428c65d0& source = *reinterpret_cast<const ShaderColor_1428c65d0*>(property + offset);
    color.red = source.red;
    color.green = source.green;
    color.blue = source.blue;
}
}   // namespace f4m_1428c65d0

// @f4 0x1428c66a0
// BSEffectShaderPropertyColorController::GetCtlrID   bseffectshaderpropertycolorcontroller.h:59
namespace f4m_1428c66b0 {
extern void* DAT_1438cb2c0[];
struct Object_1428c66b0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb2c0.
void* BSEffectShaderPropertyColorController_GetCtlrID(Object_1428c66b0* object)
{
    return DAT_1438cb2c0[object->kind];
}
}   // namespace f4m_1428c66b0

// @f4 0x1428c66c0
// BSEffectShaderPropertyColorController::QTarget   bseffectshaderpropertycolorcontroller.h:102
namespace f4m_1428c66d0 {
extern uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];
struct Object_1428c66d0 {
    char pad00[0x38];
    char* base;     // 38
    char pad40[0x10];
    uint32_t kind;  // 50
};

// base (+0x38) plus the offset the table at 0x1467332d8 gives for the kind (+0x50).
char* BSEffectShaderPropertyColorController_QTarget(Object_1428c66d0* object)
{
    return object->base + BSEffectShaderPropertyColorController_uiOffsetTableA[object->kind];
}
}   // namespace f4m_1428c66d0

// @f4 0x142b4fbf0
// `dynamic initializer for 'BSEffectShaderPropertyColorController::ms_RTTI''   bseffectshaderpropertycolorcontroller.cpp:22
namespace f4m_142b4fc00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyColorController type by name.  src: STRING "BSEffectShaderPropertyColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyColorController_ms_RTTI, "BSEffectShaderPropertyColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142b4fc00
