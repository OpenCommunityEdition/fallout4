#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aedb30
// `dynamic initializer for 'bBackgroundMouse_G''   bspcmousedevice.cpp:17
namespace f4m_142aedb40 {
// src: PC_PDB_2019 0x142aedb40: bBackgroundMouse_G. One definition, two functions: its dynamic initializer 0x142aedb40 and its atexit
// destructor 0x142bfdc50.
SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);
}   // namespace f4m_142aedb40

// @f4 0x142bfdc40
// `dynamic atexit destructor for 'bBackgroundMouse_G''
namespace f4m_142bfdc50 {
// src: PC_PDB_2019 0x142aedb40: bBackgroundMouse_G. One definition, two functions: its dynamic initializer 0x142aedb40 and its atexit
// destructor 0x142bfdc50.
SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);
}   // namespace f4m_142bfdc50
