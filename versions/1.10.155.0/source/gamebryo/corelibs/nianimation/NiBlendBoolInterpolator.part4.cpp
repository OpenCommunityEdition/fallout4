#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x142af1490
// `dynamic initializer for 'NiBlendBoolInterpolator::ms_RTTI''   niblendboolinterpolator.cpp:21
namespace f4m_142af14a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendBoolInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendBoolInterpolator type by name.  src: STRING "NiBlendBoolInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendBoolInterpolator_ms_RTTI, "NiBlendBoolInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af14a0
