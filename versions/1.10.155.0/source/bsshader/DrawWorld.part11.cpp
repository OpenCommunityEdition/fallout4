#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4c270
// `dynamic initializer for 'fBlendSplitDirShadow''   drawworld.cpp:170
namespace f4m_142b4c280 {
// src: PC_PDB_2019 0x142b4c280: fBlendSplitDirShadow. One definition, two functions: its dynamic initializer 0x142b4c280 and its atexit
// destructor 0x142c097d0.
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
}   // namespace f4m_142b4c280
