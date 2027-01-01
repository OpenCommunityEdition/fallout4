#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142af1d80
// `dynamic initializer for 'BSGrabIKNote::ms_RTTI''   bsgrabiknote.cpp:29
namespace f4m_142af1d90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrabIKNote_ms_RTTI;
extern TypeInfo BSAnimNote_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrabIKNote type by name.  src: STRING "BSGrabIKNote"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSGrabIKNote_ms_RTTI, "BSGrabIKNote", &BSAnimNote_ms_RTTI);
}
}   // namespace f4m_142af1d90
