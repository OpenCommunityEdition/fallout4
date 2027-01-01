#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x142af3050
// `dynamic initializer for 'NiPSysBoxEmitter::ms_RTTI''   nipsysboxemitter.cpp:21
namespace f4m_142af3060 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBoxEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoxEmitter type by name.  src: STRING "NiPSysBoxEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBoxEmitter_ms_RTTI, "NiPSysBoxEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af3060
