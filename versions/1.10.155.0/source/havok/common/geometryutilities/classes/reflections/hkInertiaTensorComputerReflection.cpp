#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1030
// finishLoadedObjecthkMassProperties   hkinertiatensorcomputerreflection.cpp:70
namespace f4m_141df1040 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMassProperties_f()
{
}
}   // namespace f4m_141df1040

// @f4 0x141df1040
// cleanupLoadedObjecthkMassProperties   hkinertiatensorcomputerreflection.cpp:76
namespace f4m_141df1050 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMassProperties_f()
{
}
}   // namespace f4m_141df1050

// @f4 0x141df1050
// hkMassProperties::hkMassProperties   hkinertiatensorcomputer.h:37
namespace f4m_141df1060 {
// Returns its argument unchanged.
void* hkMassProperties_ctor(void* object)
{
    return object;
}
}   // namespace f4m_141df1060

// @f4 0x141df1060
// hkMassProperties::operator new   hkinertiatensorcomputer.h:30
namespace f4m_141df1070 {
// Returns its second argument unchanged.
void* hkMassProperties_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df1070

// @f4 0x142b06b70
// `dynamic initializer for 'hkMassPropertiesClass''   hkinertiatensorcomputerreflection.cpp:60
namespace f4m_142b06b80 {
extern unsigned char hkMassPropertiesClass_Members[];
extern unsigned char hkMassPropertiesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMassPropertiesClass()
{
    hkClass_ctor(hkMassPropertiesClass_f, "hkMassProperties", 0, 80, 0, 0, 0, 0, hkMassPropertiesClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b06b80
