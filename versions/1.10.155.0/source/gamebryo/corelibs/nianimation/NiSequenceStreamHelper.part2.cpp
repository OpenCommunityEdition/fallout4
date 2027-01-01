#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x142af1cc0
// `dynamic initializer for 'NiSequenceStreamHelper::ms_RTTI''   nisequencestreamhelper.cpp:20
namespace f4m_142af1cd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSequenceStreamHelper_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSequenceStreamHelper type by name.  src: STRING "NiSequenceStreamHelper"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSequenceStreamHelper_ms_RTTI, "NiSequenceStreamHelper", &NiObjectNET_ms_RTTI);
}
}   // namespace f4m_142af1cd0
