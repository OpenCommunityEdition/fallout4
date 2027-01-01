#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142b4ca90
// `dynamic initializer for 'bWarnOnMaterialCollisions''   bsmaterialmanager.cpp:20
namespace f4m_142b4caa0 {
// src: PC_PDB_2019 0x142b4caa0: bWarnOnMaterialCollisions. One definition, two functions: its dynamic initializer 0x142b4caa0 and its atexit
// destructor 0x142c09dc0.
SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);
}   // namespace f4m_142b4caa0

// @f4 0x142c09db0
// `dynamic atexit destructor for 'bWarnOnMaterialCollisions''
namespace f4m_142c09dc0 {
// src: PC_PDB_2019 0x142b4caa0: bWarnOnMaterialCollisions. One definition, two functions: its dynamic initializer 0x142b4caa0 and its atexit
// destructor 0x142c09dc0.
SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);
}   // namespace f4m_142c09dc0
