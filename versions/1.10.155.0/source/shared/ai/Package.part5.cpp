#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a629f0
// `dynamic initializer for 'fTargetSearchRadius''   package.cpp:113
namespace f4m_142a62a00 {
// src: PC_PDB_2019 0x142a62a00: fTargetSearchRadius. One definition, two functions: its dynamic initializer 0x142a62a00 and its atexit
// destructor 0x142bbc940.
SettingT<GameSettingCollection> fTargetSearchRadius("fTargetSearchRadius", 20000.0f);
}   // namespace f4m_142a62a00
