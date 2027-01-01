#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x1429c1700
// `dynamic initializer for 'fHazardMinimumSpawnInterval''   bgshazard.cpp:66
namespace f4m_1429c1710 {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace f4m_1429c1710

// @f4 0x142b62c50
// `dynamic atexit destructor for 'fHazardDefaultTargetInterval''
namespace f4m_142b62c60 {
// src: PC_PDB_2019 0x1429c16a0: fHazardDefaultTargetInterval. One definition, two functions: its dynamic initializer 0x1429c16a0 and its atexit
// destructor 0x142b62c60.
SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);
}   // namespace f4m_142b62c60

// @f4 0x142b62c90
// `dynamic atexit destructor for 'fHazardMinimumSpawnInterval''
namespace f4m_142b62ca0 {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace f4m_142b62ca0
