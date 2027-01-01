#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d90e0
// `dynamic initializer for 'fMinSoundVel''   focollisionlistener.cpp:41
namespace f4m_1429d90f0 {
// src: PC_PDB_2019 0x1429d90f0: fMinSoundVel. One definition, two functions: its dynamic initializer 0x1429d90f0 and its atexit
// destructor 0x142b70150.
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 30.0f);
}   // namespace f4m_1429d90f0

// @f4 0x142b70140
// `dynamic atexit destructor for 'fMinSoundVel''
namespace f4m_142b70150 {
// src: PC_PDB_2019 0x1429d90f0: fMinSoundVel. One definition, two functions: its dynamic initializer 0x1429d90f0 and its atexit
// destructor 0x142b70150.
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 30.0f);
}   // namespace f4m_142b70150
