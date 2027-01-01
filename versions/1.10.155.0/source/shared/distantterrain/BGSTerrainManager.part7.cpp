#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a676a0
// `dynamic initializer for 'fCameraAboveMaxHeightThreshold''   bgsterrainmanager.cpp:80
namespace f4m_142a676b0 {
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
}   // namespace f4m_142a676b0
