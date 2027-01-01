#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b159b0
// `dynamic initializer for 'fDefaultGamepadCursorSpeed_G''   menucursor.cpp:24
namespace f4m_142b159c0 {
// src: PC_PDB_2019 0x142b159c0: fDefaultGamepadCursorSpeed_G. One definition, two functions: its dynamic initializer 0x142b159c0 and its atexit
// destructor 0x142c014a0.
SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
}   // namespace f4m_142b159c0

// @f4 0x142b15a20
// `dynamic initializer for 'fGamepadCursorDeadzone''   menucursor.cpp:30
namespace f4m_142b15a30 {
// src: PC_PDB_2019 0x142b15a30: fGamepadCursorDeadzone. One definition, two functions: its dynamic initializer 0x142b15a30 and its atexit
// destructor 0x142c014e0.
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);
}   // namespace f4m_142b15a30
