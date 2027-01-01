#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4040
// hkbVariableInfo::staticClass   hkbvariableinforeflection.cpp:83
namespace f4m_1419b4050 {
extern unsigned char hkbVariableInfoClass_f[];

void* hkbVariableInfo_staticClass()
{
    return hkbVariableInfoClass_f;
}
}   // namespace f4m_1419b4050

// @f4 0x1419b4050
// cleanupLoadedObjecthkbVariableInfo   hkbvariableinforeflection.cpp:90
namespace f4m_1419b4060 {
// Nothing to unload for a variable info record.
// src: PC_PDB_2019 0x1419b4060
void cleanupLoadedObjecthkbVariableInfo()
{
}
}   // namespace f4m_1419b4060

// @f4 0x142ae4ff0
// `dynamic initializer for 'hkbVariableInfoClass''   hkbvariableinforeflection.cpp:80
namespace f4m_142ae5000 {
extern unsigned char hkbVariableInfoEnums[];
extern unsigned char hkbVariableInfoClass_Members_f[];
extern unsigned char hkbVariableInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableInfoClass()
{
    hkClass_ctor(hkbVariableInfoClass_f, "hkbVariableInfo", 0, 6, 0, 0, hkbVariableInfoEnums, 1, hkbVariableInfoClass_Members_f, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae5000

// @f4 0x142ae5060
// `dynamic initializer for 'hkbVariableInfoClass_Members''   hkbvariableinforeflection.cpp:63
namespace f4m_142ae5070 {
extern uint64_t hkbVariableInfoVariableTypeEnum;
extern uint64_t DAT_143839a38;

void init_hkbVariableInfoClass_Members()
{
    DAT_143839a38 = hkbVariableInfoVariableTypeEnum;
}
}   // namespace f4m_142ae5070
