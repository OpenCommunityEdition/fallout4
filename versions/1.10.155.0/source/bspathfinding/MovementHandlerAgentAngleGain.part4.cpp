#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c03940
// `dynamic atexit destructor for 'fAngleGainRotationSpeedScaleC''
namespace f4m_142c03950 {
// src: PC_PDB_2019 0x142b3e080: fAngleGainRotationSpeedScaleC. One definition, two functions: its dynamic initializer 0x142b3e080 and its atexit
// destructor 0x142c03950.
SettingT<INISettingCollection> fAngleGainRotationSpeedScaleC("fAngleGainRotationSpeedMinScale:Pathfinding", 0.5f);
}   // namespace f4m_142c03950

// @f4 0x142c03980
// `dynamic atexit destructor for 'fAngleGainSpeedMinScaleC''
namespace f4m_142c03990 {
// src: PC_PDB_2019 0x142b3e0f0: fAngleGainSpeedMinScaleC. One definition, two functions: its dynamic initializer 0x142b3e0f0 and its atexit
// destructor 0x142c03990.
SettingT<INISettingCollection> fAngleGainSpeedMinScaleC("fAngleGainSpeedMinScale:Pathfinding", 0.75f);
}   // namespace f4m_142c03990
