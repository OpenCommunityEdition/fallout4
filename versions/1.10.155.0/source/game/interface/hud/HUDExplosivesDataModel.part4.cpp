#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7a100
// `dynamic initializer for 'fExplosiveIndicatorMinDamage''   hudexplosivesdatamodel.cpp:36
namespace f4m_142a7a110 {
// src: PC_PDB_2019 0x142a7a110: fExplosiveIndicatorMinDamage. One definition, two functions: its dynamic initializer 0x142a7a110 and its atexit
// destructor 0x142bc8b90.
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
}   // namespace f4m_142a7a110

// @f4 0x142a7a170
// `dynamic initializer for 'fExplosiveIndicatorMinTime''   hudexplosivesdatamodel.cpp:37
namespace f4m_142a7a180 {
// src: PC_PDB_2019 0x142a7a180: fExplosiveIndicatorMinTime. One definition, two functions: its dynamic initializer 0x142a7a180 and its atexit
// destructor 0x142bc8bd0.
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);
}   // namespace f4m_142a7a180

// @f4 0x142a7a1e0
// `dynamic initializer for 'fExplosiveIndicatorRadiusBuffer''   hudexplosivesdatamodel.cpp:34
namespace f4m_142a7a1f0 {
// src: PC_PDB_2019 0x142a7a1f0: fExplosiveIndicatorRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a7a1f0 and its atexit
// destructor 0x142bc8c10.
SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
}   // namespace f4m_142a7a1f0
