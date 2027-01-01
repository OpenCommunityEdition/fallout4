#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x142aefef0
// `dynamic initializer for 'NiFloatExtraData::ms_RTTI''   nifloatextradata.cpp:19
namespace f4m_142aeff00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraData type by name.  src: STRING "NiFloatExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatExtraData_ms_RTTI, "NiFloatExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aeff00
