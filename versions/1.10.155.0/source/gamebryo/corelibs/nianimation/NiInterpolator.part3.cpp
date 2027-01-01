#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x142af10d0
// `dynamic initializer for 'NiInterpolator::ms_RTTI''   niinterpolator.cpp:24
namespace f4m_142af10e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiInterpolator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpolator type by name.  src: STRING "NiInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiInterpolator_ms_RTTI, "NiInterpolator", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af10e0
