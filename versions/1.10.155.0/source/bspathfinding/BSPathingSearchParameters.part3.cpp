#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c04030
// `dynamic atexit destructor for 'fDefaultTangentSmoothingFactorC''
namespace f4m_142c04040 {
// src: PC_PDB_2019 0x142b40480: fDefaultTangentSmoothingFactorC. One definition, two functions: its dynamic initializer 0x142b40480 and its atexit
// destructor 0x142c04040.
SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);
}   // namespace f4m_142c04040
