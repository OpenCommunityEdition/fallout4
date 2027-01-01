#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3ed50
// `dynamic initializer for 'fDefaultAvoidBoxAvoidNodeRadiusSC''   movementpathmanageragentavoidbox.cpp:68
namespace f4m_142b3ed60 {
// src: PC_PDB_2019 0x142b3ed60: fDefaultAvoidBoxAvoidNodeRadiusSC. One definition, two functions: its dynamic initializer 0x142b3ed60 and its atexit
// destructor 0x142c03b90.
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);
}   // namespace f4m_142b3ed60

// @f4 0x142b3ede0
// `dynamic initializer for 'fMaxDistanceToOpenDoor''   movementpathmanageragentavoidbox.cpp:70
namespace f4m_142b3edf0 {
// src: PC_PDB_2019 0x142b3edf0: fMaxDistanceToOpenDoor. One definition, two functions: its dynamic initializer 0x142b3edf0 and its atexit
// destructor 0x142c03bd0.
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);
}   // namespace f4m_142b3edf0
