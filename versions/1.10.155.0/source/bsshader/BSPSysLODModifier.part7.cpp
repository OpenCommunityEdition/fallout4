#include "f4_common.h"


// @f4 0x142b4fc50
// `dynamic initializer for 'BSPSysLODModifier::ms_RTTI''   bspsyslodmodifier.cpp:23
namespace f4m_142b4fc60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysLODModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysLODModifier type by name.  src: STRING "BSPSysLODModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysLODModifier_ms_RTTI, "BSPSysLODModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142b4fc60
