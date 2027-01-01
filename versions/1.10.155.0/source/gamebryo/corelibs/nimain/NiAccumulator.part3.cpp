#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bda5a0
// NiAccumulator::CopyMembers   niaccumulator.cpp:48
namespace f4m_141bda5b0 {
void NiObject_CopyMembers();

void NiAccumulator_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace f4m_141bda5b0

// @f4 0x142af0350
// `dynamic initializer for 'NiAccumulator::ms_RTTI''   niaccumulator.cpp:19
namespace f4m_142af0360 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAccumulator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAccumulator type by name.  src: STRING "NiAccumulator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiAccumulator_ms_RTTI, "NiAccumulator", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af0360
