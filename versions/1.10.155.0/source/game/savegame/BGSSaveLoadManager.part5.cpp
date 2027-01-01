#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9d450
// `dynamic initializer for 'fAutosaveEveryXMins''   bgssaveloadmanager.cpp:172
namespace f4m_142a9d460 {
// src: PC_PDB_2019 0x142a9d460: fAutosaveEveryXMins. One definition, two functions: its dynamic initializer 0x142a9d460 and its atexit
// destructor 0x142bd8790.
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);
}   // namespace f4m_142a9d460

// @f4 0x142a9d500
// `dynamic initializer for 'fSaveGameFadeInDuration''   bgssaveloadmanager.cpp:171
namespace f4m_142a9d510 {
// src: PC_PDB_2019 0x142a9d510: fSaveGameFadeInDuration. One definition, two functions: its dynamic initializer 0x142a9d510 and its atexit
// destructor 0x142bd87d0.
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);
}   // namespace f4m_142a9d510
