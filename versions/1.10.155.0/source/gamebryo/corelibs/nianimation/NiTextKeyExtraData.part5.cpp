#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x142af1d00
// `dynamic initializer for 'NiTextKeyExtraData::ms_RTTI''   nitextkeyextradata.cpp:20
namespace f4m_142af1d10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTextKeyExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTextKeyExtraData type by name.  src: STRING "NiTextKeyExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTextKeyExtraData_ms_RTTI, "NiTextKeyExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af1d10
