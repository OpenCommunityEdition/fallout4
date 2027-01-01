#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af57c0
// `dynamic initializer for 'BSInstanceTriShape::ms_RTTI''   bsinstancetrishape.cpp:19
namespace f4m_142af57d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInstanceTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInstanceTriShape type by name.  src: STRING "BSInstanceTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSInstanceTriShape_ms_RTTI, "BSInstanceTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142af57d0
