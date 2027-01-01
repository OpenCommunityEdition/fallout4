#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142b4ca10
// `dynamic initializer for 'bDisableComputeShaderOnCombinations''   bsmeshcombinerutility.cpp:8
namespace f4m_142b4ca20 {
// src: PC_PDB_2019 0x142b4ca20: bDisableComputeShaderOnCombinations. One definition, two functions: its dynamic initializer 0x142b4ca20 and its atexit
// destructor 0x142c09d50.
SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);
}   // namespace f4m_142b4ca20

// @f4 0x142c09d40
// `dynamic atexit destructor for 'bDisableComputeShaderOnCombinations''
namespace f4m_142c09d50 {
// src: PC_PDB_2019 0x142b4ca20: bDisableComputeShaderOnCombinations. One definition, two functions: its dynamic initializer 0x142b4ca20 and its atexit
// destructor 0x142c09d50.
SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);
}   // namespace f4m_142c09d50
