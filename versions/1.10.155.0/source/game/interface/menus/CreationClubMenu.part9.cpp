#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a85b30
// `dynamic initializer for 'fSteamPollDuration''   creationclubmenu.cpp:107
namespace f4m_142a85b40 {
// src: PC_PDB_2019 0x142a85b40: fSteamPollDuration. One definition, two functions: its dynamic initializer 0x142a85b40 and its atexit
// destructor 0x142bcd550.
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);
}   // namespace f4m_142a85b40
