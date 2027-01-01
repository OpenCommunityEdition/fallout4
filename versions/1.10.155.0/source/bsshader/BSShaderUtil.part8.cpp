#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b7d0
// `dynamic initializer for 'fDefaultFOV''   bsshaderutil.cpp:106
namespace f4m_142b4b7e0 {
// src: PC_PDB_2019 0x142b4b7e0: fDefaultFOV. One definition, two functions: its dynamic initializer 0x142b4b7e0 and its atexit
// destructor 0x142c09160.
SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);
}   // namespace f4m_142b4b7e0
