#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x142af14d0
// `dynamic initializer for 'NiBlendPoint3Interpolator::ms_RTTI''   niblendpoint3interpolator.cpp:21
namespace f4m_142af14e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendPoint3Interpolator type by name.  src: STRING "NiBlendPoint3Interpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendPoint3Interpolator_ms_RTTI, "NiBlendPoint3Interpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af14e0
