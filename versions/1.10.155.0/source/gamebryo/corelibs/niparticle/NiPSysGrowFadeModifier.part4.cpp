#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142af37e0
// `dynamic initializer for 'NiPSysGrowFadeModifier::ms_RTTI''   nipsysgrowfademodifier.cpp:20
namespace f4m_142af37f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGrowFadeModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGrowFadeModifier type by name.  src: STRING "NiPSysGrowFadeModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGrowFadeModifier_ms_RTTI, "NiPSysGrowFadeModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af37f0
