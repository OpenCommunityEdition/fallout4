#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>

// @f4 0x142a7a090
// `dynamic initializer for 'fExplosiveIndicatorEvalRange''   hudexplosivesdatamodel.cpp:35
namespace f4m_142a7a0a0 {
// src: PC_PDB_2019 0x142a7a0a0: fExplosiveIndicatorEvalRange. One definition, two functions: its dynamic initializer 0x142a7a0a0 and its atexit
// destructor 0x142bc8b50.
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
}   // namespace f4m_142a7a0a0

// @f4 0x142bc8b40
// `dynamic atexit destructor for 'fExplosiveIndicatorEvalRange''
namespace f4m_142bc8b50 {
// src: PC_PDB_2019 0x142a7a0a0: fExplosiveIndicatorEvalRange. One definition, two functions: its dynamic initializer 0x142a7a0a0 and its atexit
// destructor 0x142bc8b50.
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
}   // namespace f4m_142bc8b50

// @f4 0x142bc8b80
// `dynamic atexit destructor for 'fExplosiveIndicatorMinDamage''
namespace f4m_142bc8b90 {
// src: PC_PDB_2019 0x142a7a110: fExplosiveIndicatorMinDamage. One definition, two functions: its dynamic initializer 0x142a7a110 and its atexit
// destructor 0x142bc8b90.
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
}   // namespace f4m_142bc8b90

// @f4 0x142bc8bc0
// `dynamic atexit destructor for 'fExplosiveIndicatorMinTime''
namespace f4m_142bc8bd0 {
// src: PC_PDB_2019 0x142a7a180: fExplosiveIndicatorMinTime. One definition, two functions: its dynamic initializer 0x142a7a180 and its atexit
// destructor 0x142bc8bd0.
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);
}   // namespace f4m_142bc8bd0

// @f4 0x142bc8c00
// `dynamic atexit destructor for 'fExplosiveIndicatorRadiusBuffer''
namespace f4m_142bc8c10 {
// src: PC_PDB_2019 0x142a7a1f0: fExplosiveIndicatorRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a7a1f0 and its atexit
// destructor 0x142bc8c10.
SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
}   // namespace f4m_142bc8c10
