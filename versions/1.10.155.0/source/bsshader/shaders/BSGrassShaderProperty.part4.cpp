#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142b4b850
// `dynamic initializer for 'BSGrassShaderProperty::ms_RTTI''   bsgrassshaderproperty.cpp:107
namespace f4m_142b4b860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrassShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrassShaderProperty type by name.  src: STRING "BSGrassShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSGrassShaderProperty_ms_RTTI, "BSGrassShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b4b860
