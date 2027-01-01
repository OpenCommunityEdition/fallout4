#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a81170
// `dynamic initializer for 'fPowerArmorEnvironmentalRadsMultiplier''   hudradiationmodel.cpp:39
namespace f4m_142a81180 {
// src: PC_PDB_2019 0x142a81180: fPowerArmorEnvironmentalRadsMultiplier. One definition, two functions: its dynamic initializer 0x142a81180 and its atexit
// destructor 0x142bcae40.
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);
}   // namespace f4m_142a81180
