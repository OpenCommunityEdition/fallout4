#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac2700
// `dynamic initializer for 'fAutoVanityIncrement_G''   autovanitystate.cpp:27
namespace f4m_142ac2710 {
// src: PC_PDB_2019 0x142ac2710: fAutoVanityIncrement_G. One definition, two functions: its dynamic initializer 0x142ac2710 and its atexit
// destructor 0x142bee4e0.
SettingT<INISettingCollection> fAutoVanityIncrement_G("fAutoVanityIncrement:Camera", 0.3f);
}   // namespace f4m_142ac2710

// @f4 0x142ac2790
// `dynamic initializer for 'fDefaultAutoVanityZoom_G''   autovanitystate.cpp:25
namespace f4m_142ac27a0 {
// src: PC_PDB_2019 0x142ac27a0: fDefaultAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac27a0 and its atexit
// destructor 0x142bee520.
SettingT<INISettingCollection> fDefaultAutoVanityZoom_G("fDefaultAutoVanityZoom:Camera", 300.0f);
}   // namespace f4m_142ac27a0
