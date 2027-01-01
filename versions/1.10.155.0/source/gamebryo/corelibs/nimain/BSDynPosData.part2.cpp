#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142aefa30
// `dynamic initializer for 'BSDynPosData::ms_RTTI''   bsdynposdata.cpp:22
namespace f4m_142aefa40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynPosData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynPosData type by name.  src: STRING "BSDynPosData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDynPosData_ms_RTTI, "BSDynPosData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aefa40
