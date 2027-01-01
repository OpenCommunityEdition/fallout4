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

// @f4 0x141bc9a70
// NiAVObjectPalette::LoadBinary   niavobjectpalette.cpp:40
namespace f4m_141bc9a80 {
void NiObject_LoadBinary();

void NiAVObjectPalette_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace f4m_141bc9a80

// @f4 0x141bc9a80
// NiAVObjectPalette::LinkObject   niavobjectpalette.cpp:45
namespace f4m_141bc9a90 {
void NiObject_LinkObject();

void NiAVObjectPalette_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141bc9a90

// @f4 0x141bc9a90
// NiAVObjectPalette::RegisterStreamables   niavobjectpalette.cpp:50
namespace f4m_141bc9aa0 {
char NiObject_RegisterStreamables();

bool NiAVObjectPalette_RegisterStreamables()
{
    return NiObject_RegisterStreamables() != 0;
}
}   // namespace f4m_141bc9aa0

// @f4 0x141bc9ab0
// NiAVObjectPalette::SaveBinary   niavobjectpalette.cpp:59
namespace f4m_141bc9ac0 {
void NiObject_SaveBinary();

void NiAVObjectPalette_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace f4m_141bc9ac0

// @f4 0x141bc9ac0
// NiAVObjectPalette::IsEqual   niavobjectpalette.cpp:64
namespace f4m_141bc9ad0 {
unsigned char NiObject_IsEqual();

bool NiAVObjectPalette_IsEqual()
{
    unsigned char result = NiObject_IsEqual();
    return result != 0;
}
}   // namespace f4m_141bc9ad0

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
