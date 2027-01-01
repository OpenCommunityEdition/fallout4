#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a79cb0
// `dynamic initializer for 'uHUDMessageThrottleTimeMS''   hudevents.cpp:22
namespace f4m_142a79cc0 {
// src: PC_PDB_2019 0x142a79cc0: uHUDMessageThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142a79cc0 and its atexit
// destructor 0x142bc89b0.
SettingT<INISettingCollection> uHUDMessageThrottleTimeMS("uHUDMessageThrottleTimeMS:Interface", 5000u);
}   // namespace f4m_142a79cc0

// @f4 0x142bc89a0
// `dynamic atexit destructor for 'uHUDMessageThrottleTimeMS''
namespace f4m_142bc89b0 {
// src: PC_PDB_2019 0x142a79cc0: uHUDMessageThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142a79cc0 and its atexit
// destructor 0x142bc89b0.
SettingT<INISettingCollection> uHUDMessageThrottleTimeMS("uHUDMessageThrottleTimeMS:Interface", 5000u);
}   // namespace f4m_142bc89b0
