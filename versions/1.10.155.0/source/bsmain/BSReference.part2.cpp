#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af5850
// `dynamic initializer for 'BSNodeReferences::ms_RTTI''   bsreference.cpp:25
namespace f4m_142af5860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNodeReferences_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNodeReferences type by name.  src: STRING "BSNodeReferences"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNodeReferences_ms_RTTI, "BSNodeReferences", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af5860

// @f4 0x142af5870
// `dynamic initializer for 'BSReference::ms_RTTI''   bsreference.cpp:24
namespace f4m_142af5880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSReference_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSReference type by name.  src: STRING "BSReference"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSReference_ms_RTTI, "BSReference", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af5880
