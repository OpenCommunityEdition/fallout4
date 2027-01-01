#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a86a90
// `dynamic initializer for 'fLoadGameFadeSecs''   pausemenu.cpp:78
namespace f4m_142a86aa0 {
// src: PC_PDB_2019 0x142a86aa0: fLoadGameFadeSecs. One definition, two functions: its dynamic initializer 0x142a86aa0 and its atexit
// destructor 0x142bce4f0.
SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
}   // namespace f4m_142a86aa0
