#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d45d0
// `dynamic initializer for 'uQuestTargetRepathInterval''   bgsquestobjective.cpp:360
namespace f4m_1429d45e0 {
// src: PC_PDB_2019 0x1429d45e0: uQuestTargetRepathInterval. One definition, two functions: its dynamic initializer 0x1429d45e0 and its atexit
// destructor 0x142b6da20.
SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
}   // namespace f4m_1429d45e0

// @f4 0x142b6da10
// `dynamic atexit destructor for 'uQuestTargetRepathInterval''
namespace f4m_142b6da20 {
// src: PC_PDB_2019 0x1429d45e0: uQuestTargetRepathInterval. One definition, two functions: its dynamic initializer 0x1429d45e0 and its atexit
// destructor 0x142b6da20.
SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
}   // namespace f4m_142b6da20
