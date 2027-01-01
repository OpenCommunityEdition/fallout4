#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a86370
// `dynamic initializer for 'fEULATimeOutSeconds''   mainmenu_modmanager.cpp:75
namespace f4m_142a86380 {
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);
}   // namespace f4m_142a86380

// @f4 0x142a863e0
// `dynamic initializer for 'fModLimitVisibilityThreshold''   mainmenu_modmanager.cpp:79
namespace f4m_142a863f0 {
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
}   // namespace f4m_142a863f0
