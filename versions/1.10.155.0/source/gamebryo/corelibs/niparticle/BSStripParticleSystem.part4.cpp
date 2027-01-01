#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x142af2780
// `dynamic initializer for 'BSStripParticleSystem::ms_RTTI''   bsstripparticlesystem.cpp:13
namespace f4m_142af2790 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSStripParticleSystem_ms_RTTI;
extern TypeInfo NiParticleSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSStripParticleSystem type by name.  src: STRING "BSStripParticleSystem"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSStripParticleSystem_ms_RTTI, "BSStripParticleSystem", &NiParticleSystem_ms_RTTI);
}
}   // namespace f4m_142af2790
