#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af5970
// `dynamic initializer for 'BSPSysStripUpdateModifier::ms_RTTI''   bspsysstripupdatemodifier.cpp:14
namespace f4m_142af5980 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysStripUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysStripUpdateModifier type by name.  src: STRING "BSPSysStripUpdateModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysStripUpdateModifier_ms_RTTI, "BSPSysStripUpdateModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af5980
