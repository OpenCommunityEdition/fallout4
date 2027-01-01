#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84910
// `dynamic initializer for 'fPipboyGridMoveSpeed''   levelupmenu.cpp:50
namespace f4m_142a84920 {
// src: PC_PDB_2019 0x142a84920: fPipboyGridMoveSpeed. One definition, two functions: its dynamic initializer 0x142a84920 and its atexit
// destructor 0x142bcc860.
SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);
}   // namespace f4m_142a84920

// @f4 0x142a849f0
// `dynamic initializer for 'fPipboyGridZoomWheelSpeed''   levelupmenu.cpp:52
namespace f4m_142a84a00 {
// src: PC_PDB_2019 0x142a84a00: fPipboyGridZoomWheelSpeed. One definition, two functions: its dynamic initializer 0x142a84a00 and its atexit
// destructor 0x142bcc8e0.
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
}   // namespace f4m_142a84a00
