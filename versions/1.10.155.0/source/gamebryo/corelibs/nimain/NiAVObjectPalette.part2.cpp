#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc9a60
// NiAVObjectPalette::CopyMembers   niavobjectpalette.cpp:31
namespace f4m_141bc9a70 {
void NiObject_CopyMembers();

void NiAVObjectPalette_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace f4m_141bc9a70

// @f4 0x142aefac0
// `dynamic initializer for 'NiAVObjectPalette::ms_RTTI''   niavobjectpalette.cpp:21
namespace f4m_142aefad0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAVObjectPalette_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObjectPalette type by name.  src: STRING "NiAVObjectPalette"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiAVObjectPalette_ms_RTTI, "NiAVObjectPalette", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aefad0
