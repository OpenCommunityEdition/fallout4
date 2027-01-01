#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af4680
// `dynamic initializer for 'BSXFlags::ms_RTTI''   bsxflags.cpp:24
namespace f4m_142af4690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSXFlags_ms_RTTI;
extern TypeInfo NiIntegerExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSXFlags type by name.  src: STRING "BSXFlags"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSXFlags_ms_RTTI, "BSXFlags", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace f4m_142af4690
