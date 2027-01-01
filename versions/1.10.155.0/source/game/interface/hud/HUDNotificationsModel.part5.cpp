#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7fe30
// `dynamic initializer for 'fQuestFadePerSecond''   hudnotificationsmodel.cpp:62
namespace f4m_142a7fe40 {
// src: PC_PDB_2019 0x142a7fe40: fQuestFadePerSecond. One definition, two functions: its dynamic initializer 0x142a7fe40 and its atexit
// destructor 0x142bca3c0.
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);
}   // namespace f4m_142a7fe40

// @f4 0x142a7fea0
// `dynamic initializer for 'fXPAnimSpeed''   hudnotificationsmodel.cpp:67
namespace f4m_142a7feb0 {
// src: PC_PDB_2019 0x142a7feb0: fXPAnimSpeed. One definition, two functions: its dynamic initializer 0x142a7feb0 and its atexit
// destructor 0x142bca400.
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
}   // namespace f4m_142a7feb0
