#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x142af0210
// `dynamic initializer for 'NiVectorExtraData::ms_RTTI''   nivectorextradata.cpp:19
namespace f4m_142af0220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiVectorExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiVectorExtraData type by name.  src: STRING "NiVectorExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiVectorExtraData_ms_RTTI, "NiVectorExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af0220
