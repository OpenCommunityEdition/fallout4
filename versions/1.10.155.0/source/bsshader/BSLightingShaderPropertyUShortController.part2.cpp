#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x1428c5270
// BSLightingShaderPropertyUShortController::GetTargetFloatValue   bslightingshaderpropertyushortcontroller.cpp:132
namespace f4m_1428c5280 {
struct Inner { uint8_t unknown0[0x58]; uint16_t* f58; };
struct Obj { uint8_t unknown0[0x38]; Inner* f38; uint8_t unknown40[0x10]; uint32_t f50; };
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[];
// Looks up the indexed word and writes it to out as a float.
void BSLightingShaderPropertyUShortController_GetTargetFloatValue(Obj* a, float* out)
{
    uint32_t idx = BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[a->f50];
    uint16_t v = a->f38->f58[idx];
    *out = (float)v;
}
}   // namespace f4m_1428c5280

// @f4 0x1428c5440
// BSLightingShaderPropertyUShortController::GetCtlrID   bslightingshaderpropertyushortcontroller.h:63
namespace f4m_1428c5450 {
extern void* DAT_1438cb110[];
struct Object_1428c5450 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb110.
void* BSLightingShaderPropertyUShortController_GetCtlrID(Object_1428c5450* object)
{
    return DAT_1438cb110[object->kind];
}
}   // namespace f4m_1428c5450

// @f4 0x1428c5460
// BSLightingShaderPropertyUShortController::QTarget   bslightingshaderpropertyushortcontroller.h:106
namespace f4m_1428c5470 {
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[];
struct Inner_1428c5470 {
    char pad00[0x58];
    uint16_t* base;  // 58
};
struct Object_1428c5470 {
    char pad00[0x38];
    Inner_1428c5470* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 16-bit element the table at 0x146733270 gives for the kind.
uint16_t* BSLightingShaderPropertyUShortController_QTarget(Object_1428c5470* object)
{
    uint32_t index = BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[object->kind];
    return &object->inner->base[index];
}
}   // namespace f4m_1428c5470

// @f4 0x142b4fb80
// `dynamic initializer for 'BSLightingShaderPropertyUShortController::ms_RTTI''   bslightingshaderpropertyushortcontroller.cpp:22
namespace f4m_142b4fb90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyUShortController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyUShortController type by name.  src: STRING "BSLightingShaderPropertyUShortController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyUShortController_ms_RTTI, "BSLightingShaderPropertyUShortController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fb90
