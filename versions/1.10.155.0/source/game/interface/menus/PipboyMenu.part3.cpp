#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a88410
// `dynamic initializer for 'fGamepadCursorSpeedPipboy_G''   pipboymenu.cpp:58
namespace f4m_142a88420 {
// src: PC_PDB_2019 0x142a88420: fGamepadCursorSpeedPipboy_G. One definition, two functions: its dynamic initializer 0x142a88420 and its atexit
// destructor 0x142bcf1d0.
SettingT<INISettingCollection> fGamepadCursorSpeedPipboy_G("fGamepadCursorSpeed:Pipboy", 500.0f);
}   // namespace f4m_142a88420

// @f4 0x142a884a0
// `dynamic initializer for 'fPipboyDeadZone''   pipboymenu.cpp:1196
namespace f4m_142a884b0 {
// src: PC_PDB_2019 0x142a884b0: fPipboyDeadZone. One definition, two functions: its dynamic initializer 0x142a884b0 and its atexit
// destructor 0x142bcf210.
SettingT<INISettingCollection> fPipboyDeadZone("fPipboyDeadZone:Interface", 0.85f);
}   // namespace f4m_142a884b0

// @f4 0x142a88510
// `dynamic initializer for 'fPipboyItemRotateSpeed''   pipboymenu.cpp:67
namespace f4m_142a88520 {
// src: PC_PDB_2019 0x142a88520: fPipboyItemRotateSpeed. One definition, two functions: its dynamic initializer 0x142a88520 and its atexit
// destructor 0x142bcf250.
SettingT<INISettingCollection> fPipboyItemRotateSpeed("fPipboyItemRotateSpeed", 0.5f);
}   // namespace f4m_142a88520
