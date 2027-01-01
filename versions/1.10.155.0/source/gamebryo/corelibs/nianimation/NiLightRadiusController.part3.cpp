#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x142af1950
// `dynamic initializer for 'NiLightRadiusController::ms_RTTI''   nilightradiuscontroller.cpp:13
namespace f4m_142af1960 {
// The engine's type description; only its address is used here.
struct NiRTTI;

// Description of a light-radius controller type.
extern NiRTTI NiLightRadiusController_ms_RTTI;
// Description of the float-controller base type.
extern NiRTTI NiFloatInterpController_ms_RTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* typeInfo, const char* name, const NiRTTI* baseTypeInfo);

// Initialise the type description of the light-radius controller.
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightRadiusController_ms_RTTI, "NiLightRadiusController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142af1960
