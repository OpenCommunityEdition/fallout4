#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x142af3bd0
// `dynamic initializer for 'NiPSysResetOnLoopCtlr::ms_RTTI''   nipsysresetonloopctlr.cpp:20
namespace f4m_142af3be0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysResetOnLoopCtlr_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysResetOnLoopCtlr type by name.  src: STRING "NiPSysResetOnLoopCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysResetOnLoopCtlr_ms_RTTI, "NiPSysResetOnLoopCtlr", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af3be0
