#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142aeef90
// `dynamic initializer for 'NiProperty::ms_RTTI''   niproperty.cpp:20
namespace f4m_142aeefa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiProperty_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiProperty type by name.  src: STRING "NiProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiProperty_ms_RTTI, "NiProperty", &NiObjectNET_ms_RTTI);
}
}   // namespace f4m_142aeefa0
