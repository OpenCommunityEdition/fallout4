#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3e070
// `dynamic initializer for 'fAngleGainRotationSpeedScaleC''   movementhandleragentanglegain.cpp:17
namespace f4m_142b3e080 {
// src: PC_PDB_2019 0x142b3e080: fAngleGainRotationSpeedScaleC. One definition, two functions: its dynamic initializer 0x142b3e080 and its atexit
// destructor 0x142c03950.
SettingT<INISettingCollection> fAngleGainRotationSpeedScaleC("fAngleGainRotationSpeedMinScale:Pathfinding", 0.5f);
}   // namespace f4m_142b3e080

// @f4 0x142b3e0e0
// `dynamic initializer for 'fAngleGainSpeedMinScaleC''   movementhandleragentanglegain.cpp:16
namespace f4m_142b3e0f0 {
// src: PC_PDB_2019 0x142b3e0f0: fAngleGainSpeedMinScaleC. One definition, two functions: its dynamic initializer 0x142b3e0f0 and its atexit
// destructor 0x142c03990.
SettingT<INISettingCollection> fAngleGainSpeedMinScaleC("fAngleGainSpeedMinScale:Pathfinding", 0.75f);
}   // namespace f4m_142b3e0f0
