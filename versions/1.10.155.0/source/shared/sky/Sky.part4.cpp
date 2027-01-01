#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429da9c0
// `dynamic initializer for 'fAuroraFadeOutStart''   sky.cpp:133
namespace f4m_1429da9d0 {
// src: PC_PDB_2019 0x1429da9d0: fAuroraFadeOutStart. One definition, two functions: its dynamic initializer 0x1429da9d0 and its atexit
// destructor 0x142b70d50.
SettingT<GameSettingCollection> fAuroraFadeOutStart("fAuroraFadeOutStart", 5.0f);
}   // namespace f4m_1429da9d0
