#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x142af2710
// `dynamic initializer for 'NiPSysCylinderEmitter::ms_RTTI''   nipsyscylinderemitter.cpp:21
namespace f4m_142af2720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysCylinderEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCylinderEmitter type by name.  src: STRING "NiPSysCylinderEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysCylinderEmitter_ms_RTTI, "NiPSysCylinderEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af2720
