#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x142af00b0
// `dynamic initializer for 'NiSpotLight::ms_RTTI''   nispotlight.cpp:19
namespace f4m_142af00c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSpotLight_ms_RTTI;
extern TypeInfo NiPointLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSpotLight type by name.  src: STRING "NiSpotLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSpotLight_ms_RTTI, "NiSpotLight", &NiPointLight_ms_RTTI);
}
}   // namespace f4m_142af00c0
