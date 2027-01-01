#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x142af3d20
// `dynamic initializer for 'NiPSysSphereEmitter::ms_RTTI''   nipsyssphereemitter.cpp:21
namespace f4m_142af3d30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphereEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphereEmitter type by name.  src: STRING "NiPSysSphereEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphereEmitter_ms_RTTI, "NiPSysSphereEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af3d30
