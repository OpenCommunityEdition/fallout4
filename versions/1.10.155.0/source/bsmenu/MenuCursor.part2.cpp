#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b15a90
// `dynamic initializer for 'iGamepadCursorMouseOverride''   menucursor.cpp:27
namespace f4m_142b15aa0 {
// src: PC_PDB_2019 0x142b15aa0: iGamepadCursorMouseOverride. One definition, two functions: its dynamic initializer 0x142b15aa0 and its atexit
// destructor 0x142c01520.
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
}   // namespace f4m_142b15aa0

// @f4 0x142c01490
// `dynamic atexit destructor for 'fDefaultGamepadCursorSpeed_G''
namespace f4m_142c014a0 {
// src: PC_PDB_2019 0x142b159c0: fDefaultGamepadCursorSpeed_G. One definition, two functions: its dynamic initializer 0x142b159c0 and its atexit
// destructor 0x142c014a0.
SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
}   // namespace f4m_142c014a0

// @f4 0x142c014d0
// `dynamic atexit destructor for 'fGamepadCursorDeadzone''
namespace f4m_142c014e0 {
// src: PC_PDB_2019 0x142b15a30: fGamepadCursorDeadzone. One definition, two functions: its dynamic initializer 0x142b15a30 and its atexit
// destructor 0x142c014e0.
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);
}   // namespace f4m_142c014e0

// @f4 0x142c01510
// `dynamic atexit destructor for 'iGamepadCursorMouseOverride''
namespace f4m_142c01520 {
// src: PC_PDB_2019 0x142b15aa0: iGamepadCursorMouseOverride. One definition, two functions: its dynamic initializer 0x142b15aa0 and its atexit
// destructor 0x142c01520.
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
}   // namespace f4m_142c01520
