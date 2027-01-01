#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x142af14b0
// `dynamic initializer for 'NiBlendColorInterpolator::ms_RTTI''   niblendcolorinterpolator.cpp:21
namespace f4m_142af14c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendColorInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendColorInterpolator type by name.  src: STRING "NiBlendColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendColorInterpolator_ms_RTTI, "NiBlendColorInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af14c0
