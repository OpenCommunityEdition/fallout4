#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <new>

// @f4 0x142af2aa0
// `dynamic initializer for 'NiPSysData::ms_RTTI''   nipsysdata.cpp:20
namespace f4m_142af2ab0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysData_ms_RTTI;
extern TypeInfo NiParticlesData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysData type by name.  src: STRING "NiPSysData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysData_ms_RTTI, "NiPSysData", &NiParticlesData_ms_RTTI);
}
}   // namespace f4m_142af2ab0
