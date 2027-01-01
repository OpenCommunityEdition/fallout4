#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a92c10
// `dynamic initializer for 'fRadioStaticBurstFreq''   pipboyradiocontroller.cpp:20
namespace f4m_142a92c20 {
// src: PC_PDB_2019 0x142a92c20: fRadioStaticBurstFreq. One definition, two functions: its dynamic initializer 0x142a92c20 and its atexit
// destructor 0x142bd4010.
SettingT<INISettingCollection> fRadioStaticBurstFreq("fRadioStaticBurstFreq:Pipboy", 0.05f);
}   // namespace f4m_142a92c20

// @f4 0x142a92c80
// `dynamic initializer for 'fRadioStationChaseSpeed''   pipboyradiocontroller.cpp:21
namespace f4m_142a92c90 {
// src: PC_PDB_2019 0x142a92c90: fRadioStationChaseSpeed. One definition, two functions: its dynamic initializer 0x142a92c90 and its atexit
// destructor 0x142bd4050.
SettingT<INISettingCollection> fRadioStationChaseSpeed("fRadioStationChaseSpeed:Pipboy", 1.0f);
}   // namespace f4m_142a92c90
