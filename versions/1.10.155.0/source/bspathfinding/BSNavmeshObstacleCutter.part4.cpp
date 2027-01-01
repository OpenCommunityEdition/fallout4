#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b402c0
// `dynamic initializer for 'fMaxHeightFromNavmeshToObstacleBoxBottomC''   bsnavmeshobstaclecutter.cpp:38
namespace f4m_142b402d0 {
// src: PC_PDB_2019 0x142b402d0: fMaxHeightFromNavmeshToObstacleBoxBottomC. One definition, two functions: its dynamic initializer 0x142b402d0 and its atexit
// destructor 0x142c03f80.
SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
}   // namespace f4m_142b402d0

// @f4 0x142b40330
// `dynamic initializer for 'fMaxHeightFromObstacleBoxTopToNavmeshC''   bsnavmeshobstaclecutter.cpp:39
namespace f4m_142b40340 {
// src: PC_PDB_2019 0x142b40340: fMaxHeightFromObstacleBoxTopToNavmeshC. One definition, two functions: its dynamic initializer 0x142b40340 and its atexit
// destructor 0x142c03fc0.
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);
}   // namespace f4m_142b40340
