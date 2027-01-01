#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac2860
// `dynamic initializer for 'fVertibirdAutoVanityZoom_G''   autovanitystate.cpp:26
namespace f4m_142ac2870 {
// src: PC_PDB_2019 0x142ac2870: fVertibirdAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac2870 and its atexit
// destructor 0x142bee560.
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
}   // namespace f4m_142ac2870

// @f4 0x142bee4d0
// `dynamic atexit destructor for 'fAutoVanityIncrement_G''
namespace f4m_142bee4e0 {
// src: PC_PDB_2019 0x142ac2710: fAutoVanityIncrement_G. One definition, two functions: its dynamic initializer 0x142ac2710 and its atexit
// destructor 0x142bee4e0.
SettingT<INISettingCollection> fAutoVanityIncrement_G("fAutoVanityIncrement:Camera", 0.3f);
}   // namespace f4m_142bee4e0

// @f4 0x142bee510
// `dynamic atexit destructor for 'fDefaultAutoVanityZoom_G''
namespace f4m_142bee520 {
// src: PC_PDB_2019 0x142ac27a0: fDefaultAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac27a0 and its atexit
// destructor 0x142bee520.
SettingT<INISettingCollection> fDefaultAutoVanityZoom_G("fDefaultAutoVanityZoom:Camera", 300.0f);
}   // namespace f4m_142bee520

// @f4 0x142bee550
// `dynamic atexit destructor for 'fVertibirdAutoVanityZoom_G''
namespace f4m_142bee560 {
// src: PC_PDB_2019 0x142ac2870: fVertibirdAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac2870 and its atexit
// destructor 0x142bee560.
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
}   // namespace f4m_142bee560
