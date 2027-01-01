#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142af4140
// `dynamic initializer for 'NiPSysModifierBoolCtlr::ms_RTTI''   nipsysmodifierboolctlr.cpp:22
namespace f4m_142af4150 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierBoolCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierBoolCtlr type by name.  src: STRING "NiPSysModifierBoolCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierBoolCtlr_ms_RTTI, "NiPSysModifierBoolCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
}   // namespace f4m_142af4150
