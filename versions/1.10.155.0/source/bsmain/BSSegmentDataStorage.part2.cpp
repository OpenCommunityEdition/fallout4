#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af57e0
// `dynamic initializer for 'BSSegmentDataStorage::TagS''   bssegmentdatastorage.cpp:25
namespace f4m_142af57f0 {
class BSFixedString;

extern BSFixedString BSSegmentDataStorage_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeSEGDATAFixedString()
{
    BSFixedString_ctor(&BSSegmentDataStorage_TagS, "SEGDATA");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af57f0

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

// @f4 0x142bfec10
// `dynamic atexit destructor for 'BSSegmentDataStorage::TagS''
namespace f4m_142bfec20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSSegmentDataStorage_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSSegmentDataStorage_TagS); }
}   // namespace f4m_142bfec20
