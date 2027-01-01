#include "f4_common.h"
#include "Setting.h"

// @f4 0x142abb5d0
// `dynamic initializer for 'fDebugCombatTextSize''   combatutilities.cpp:117
namespace f4m_142abb5e0 {
// src: PC_PDB_2019 0x142abb5e0: fDebugCombatTextSize. One definition, two functions: its dynamic initializer 0x142abb5e0 and its atexit
// destructor 0x142beb1f0.
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
}   // namespace f4m_142abb5e0

// @f4 0x142abb640
// `dynamic initializer for 'fLowPerfCombatantVoiceDistance''   combatutilities.cpp:114
namespace f4m_142abb650 {
// src: PC_PDB_2019 0x142abb650: fLowPerfCombatantVoiceDistance. One definition, two functions: its dynamic initializer 0x142abb650 and its atexit
// destructor 0x142beb230.
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
}   // namespace f4m_142abb650
