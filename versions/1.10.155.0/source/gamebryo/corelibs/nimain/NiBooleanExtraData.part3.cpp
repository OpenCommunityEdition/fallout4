#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x142aefe40
// `dynamic initializer for 'NiBooleanExtraData::ms_RTTI''   nibooleanextradata.cpp:20
namespace f4m_142aefe50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBooleanExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBooleanExtraData type by name.  src: STRING "NiBooleanExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBooleanExtraData_ms_RTTI, "NiBooleanExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aefe50
