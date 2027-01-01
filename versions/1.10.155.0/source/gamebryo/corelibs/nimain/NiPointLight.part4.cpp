#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142aeee10
// `dynamic initializer for 'NiPointLight::ms_RTTI''   nipointlight.cpp:19
namespace f4m_142aeee20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPointLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPointLight type by name.  src: STRING "NiPointLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPointLight_ms_RTTI, "NiPointLight", &NiLight_ms_RTTI);
}
}   // namespace f4m_142aeee20
