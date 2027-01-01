#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142b4fc10
// `dynamic initializer for 'BSNiAlphaPropertyTestRefController::ms_RTTI''   bsnialphapropertytestrefcontroller.cpp:20
namespace f4m_142b4fc20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNiAlphaPropertyTestRefController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiAlphaPropertyTestRefController type by name.  src: STRING "BSNiAlphaPropertyTestRefController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNiAlphaPropertyTestRefController_ms_RTTI, "BSNiAlphaPropertyTestRefController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fc20
