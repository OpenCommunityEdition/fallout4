#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaf540
// `dynamic initializer for 'fMinStairSpeedSC''   movementhandleragentstairshelper.cpp:27
namespace f4m_142aaf550 {
// src: PC_PDB_2019 0x142aaf550: fMinStairSpeedSC. One definition, two functions: its dynamic initializer 0x142aaf550 and its atexit
// destructor 0x142be5460.
SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);
}   // namespace f4m_142aaf550
