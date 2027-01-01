#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x142af1030
// `dynamic initializer for 'BSBlendTreadTransfInterpolator::ms_RTTI''   bsblendtreadtransfinterpolator.cpp:24
namespace f4m_142af1040 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlendTreadTransfInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlendTreadTransfInterpolator type by name.  src: STRING "BSBlendTreadTransfInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBlendTreadTransfInterpolator_ms_RTTI, "BSBlendTreadTransfInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1040
