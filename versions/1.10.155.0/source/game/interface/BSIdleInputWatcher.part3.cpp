#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a756e0
// `dynamic initializer for 'fSecsBeforeIdle''   bsidleinputwatcher.cpp:23
namespace f4m_142a756f0 {
// src: PC_PDB_2019 0x142a756f0: fSecsBeforeIdle. One definition, two functions: its dynamic initializer 0x142a756f0 and its atexit
// destructor 0x142bc6d90.
SettingT<INISettingCollection> fSecsBeforeIdle("fSecsBeforeIdle:General", 120.0f);
}   // namespace f4m_142a756f0
