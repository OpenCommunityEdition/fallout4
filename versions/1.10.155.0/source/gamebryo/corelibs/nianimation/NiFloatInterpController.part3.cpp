#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x142af2340
// `dynamic initializer for 'NiFloatInterpController::ms_RTTI''   nifloatinterpcontroller.cpp:23
namespace f4m_142af2350 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatInterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpController type by name.  src: STRING "NiFloatInterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatInterpController_ms_RTTI, "NiFloatInterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af2350
