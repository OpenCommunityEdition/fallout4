#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bc69a0
// BSDynPosData::CreateClone   bsdynposdata.cpp:34
namespace f4m_141bc69b0 {
class BSDynPosData;

BSDynPosData* BSDynPosData_CreateClone(BSDynPosData* self)
{
    return self;
}
}   // namespace f4m_141bc69b0

// @f4 0x142aefa00
// `dynamic initializer for 'BSDynPosData::TagS''   bsdynposdata.cpp:24
namespace f4m_142aefa10 {
class BSFixedString;

extern BSFixedString BSDynPosData_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeDynPosDataFixedString()
{
    BSFixedString_ctor(&BSDynPosData_TagS, "DynPosData");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142aefa10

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

// @f4 0x142bfe0c0
// `dynamic atexit destructor for 'BSDynPosData::TagS''
namespace f4m_142bfe0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDynPosData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSDynPosData_TagS); }
}   // namespace f4m_142bfe0d0
