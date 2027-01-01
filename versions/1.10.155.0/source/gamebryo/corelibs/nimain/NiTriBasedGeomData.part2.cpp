#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bdb090
// NiTriBasedGeomData::IsEqual   nitribasedgeomdata.cpp:86
namespace f4m_141bdb0a0 {
extern uint64_t NiGeometryData_IsEqual(void);

uint8_t NiTriBasedGeomData_IsEqual(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = NiGeometryData_IsEqual();
  if ((char)value1 == '\0') {
    return (uint8_t)(value1);
  }
  return (*(short *)(argument1 + 0x70) == *(short *)(argument2 + 0x70));
}
}   // namespace f4m_141bdb0a0

// @f4 0x142af0430
// `dynamic initializer for 'NiTriBasedGeomData::ms_RTTI''   nitribasedgeomdata.cpp:21
namespace f4m_142af0440 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeomData_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeomData type by name.  src: STRING "NiTriBasedGeomData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeomData_ms_RTTI, "NiTriBasedGeomData", &NiGeometryData_ms_RTTI);
}
}   // namespace f4m_142af0440
