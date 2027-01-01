#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd4000
// `dynamic atexit destructor for 'fRadioStaticBurstFreq''
namespace f4m_142bd4010 {
// src: PC_PDB_2019 0x142a92c20: fRadioStaticBurstFreq. One definition, two functions: its dynamic initializer 0x142a92c20 and its atexit
// destructor 0x142bd4010.
SettingT<INISettingCollection> fRadioStaticBurstFreq("fRadioStaticBurstFreq:Pipboy", 0.05f);
}   // namespace f4m_142bd4010

// @f4 0x142bd4040
// `dynamic atexit destructor for 'fRadioStationChaseSpeed''
namespace f4m_142bd4050 {
// src: PC_PDB_2019 0x142a92c90: fRadioStationChaseSpeed. One definition, two functions: its dynamic initializer 0x142a92c90 and its atexit
// destructor 0x142bd4050.
SettingT<INISettingCollection> fRadioStationChaseSpeed("fRadioStationChaseSpeed:Pipboy", 1.0f);
}   // namespace f4m_142bd4050
