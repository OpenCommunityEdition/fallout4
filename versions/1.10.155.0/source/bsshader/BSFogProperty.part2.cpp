#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x142b4f4f0
// `dynamic initializer for 'BSFogProperty::ms_RTTI''   bsfogproperty.cpp:25
namespace f4m_142b4f500 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFogProperty_ms_RTTI;
extern TypeInfo NiFogProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFogProperty type by name.  src: STRING "BSFogProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSFogProperty_ms_RTTI, "BSFogProperty", &NiFogProperty_ms_RTTI);
}
}   // namespace f4m_142b4f500
