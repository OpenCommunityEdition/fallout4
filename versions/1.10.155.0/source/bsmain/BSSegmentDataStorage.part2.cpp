#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af5810
// `dynamic initializer for 'BSSegmentDataStorage::ms_RTTI''   bssegmentdatastorage.cpp:23
namespace f4m_142af5820 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSegmentDataStorage_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSegmentDataStorage type by name.  src: STRING "BSSegmentDataStorage"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSSegmentDataStorage_ms_RTTI, "BSSegmentDataStorage", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af5820
