#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142b51460
// `dynamic initializer for 'BSLines::ms_RTTI''   bslines.cpp:21
namespace f4m_142b51470 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLines_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLines type by name.  src: STRING "BSLines"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLines_ms_RTTI, "BSLines", &BSGeometry_ms_RTTI);
}
}   // namespace f4m_142b51470
