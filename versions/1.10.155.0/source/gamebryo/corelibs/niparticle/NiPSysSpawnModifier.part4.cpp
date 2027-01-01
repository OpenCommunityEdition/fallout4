#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x142af3cb0
// `dynamic initializer for 'NiPSysSpawnModifier::ms_RTTI''   nipsysspawnmodifier.cpp:20
namespace f4m_142af3cc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSpawnModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSpawnModifier type by name.  src: STRING "NiPSysSpawnModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSpawnModifier_ms_RTTI, "NiPSysSpawnModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3cc0
