#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3cda0
// `dynamic initializer for 'fMaxCollisionTimeSC''   movementplannerarbiter.cpp:45
namespace f4m_142b3cdb0 {
// src: PC_PDB_2019 0x142b3cdb0: fMaxCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3cdb0 and its atexit
// destructor 0x142c03340.
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);
}   // namespace f4m_142b3cdb0

// @f4 0x142b3ce10
// `dynamic initializer for 'fMinCollisionTimeSC''   movementplannerarbiter.cpp:44
namespace f4m_142b3ce20 {
// src: PC_PDB_2019 0x142b3ce20: fMinCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3ce20 and its atexit
// destructor 0x142c03380.
SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);
}   // namespace f4m_142b3ce20

// @f4 0x142b3ce80
// `dynamic initializer for 'fSlowDownMultiplierSC''   movementplannerarbiter.cpp:47
namespace f4m_142b3ce90 {
// src: PC_PDB_2019 0x142b3ce90: fSlowDownMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3ce90 and its atexit
// destructor 0x142c033c0.
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);
}   // namespace f4m_142b3ce90
