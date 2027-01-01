#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c5fb0
// `dynamic initializer for 'fAutoDoorActivateDistance''   tesobjectdoor.cpp:96
namespace f4m_1429c5fc0 {
// src: PC_PDB_2019 0x1429c5fc0: fAutoDoorActivateDistance. One definition, two functions: its dynamic initializer 0x1429c5fc0 and its atexit
// destructor 0x142b65360.
SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
}   // namespace f4m_1429c5fc0
