#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaf170
// `dynamic initializer for 'fSprintAccelerationMultSC''   movementhandleragentsprintactiontrigger.cpp:29
namespace f4m_142aaf180 {
// src: PC_PDB_2019 0x142aaf180: fSprintAccelerationMultSC. One definition, two functions: its dynamic initializer 0x142aaf180 and its atexit
// destructor 0x142be52f0.
SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
}   // namespace f4m_142aaf180

// @f4 0x142aaf1e0
// `dynamic initializer for 'fSprintAngleToPathThresholdSC''   movementhandleragentsprintactiontrigger.cpp:31
namespace f4m_142aaf1f0 {
// src: PC_PDB_2019 0x142aaf1f0: fSprintAngleToPathThresholdSC. One definition, two functions: its dynamic initializer 0x142aaf1f0 and its atexit
// destructor 0x142be5330.
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);
}   // namespace f4m_142aaf1f0

// @f4 0x142aaf250
// `dynamic initializer for 'fSprintDistToPathThresholdRadiusMultSC''   movementhandleragentsprintactiontrigger.cpp:30
namespace f4m_142aaf260 {
// src: PC_PDB_2019 0x142aaf260: fSprintDistToPathThresholdRadiusMultSC. One definition, two functions: its dynamic initializer 0x142aaf260 and its atexit
// destructor 0x142be5370.
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
}   // namespace f4m_142aaf260
