#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b392b0
// `dynamic initializer for 'fPOVSmootherAvoidNodeCost''   bspathsmootherpov.cpp:25
namespace f4m_142b392c0 {
// src: PC_PDB_2019 0x142b392c0: fPOVSmootherAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142b392c0 and its atexit
// destructor 0x142c021e0.
SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);
}   // namespace f4m_142b392c0
