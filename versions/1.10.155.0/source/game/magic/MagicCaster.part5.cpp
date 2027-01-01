#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a96a90
// `dynamic initializer for 'bMagicDebug''   magiccaster.cpp:1982
namespace f4m_142a96aa0 {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace f4m_142a96aa0

// @f4 0x142a96b80
// `dynamic initializer for 'fMagicTargetLocationNormalActorRadius''   magiccaster.cpp:597
namespace f4m_142a96b90 {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace f4m_142a96b90

// @f4 0x142bd5520
// `dynamic atexit destructor for 'bMagicDebug''
namespace f4m_142bd5530 {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace f4m_142bd5530

// @f4 0x142bd5560
// `dynamic atexit destructor for 'fMagicTargetLocationExtraLargeActorRadius''
namespace f4m_142bd5570 {
// src: PC_PDB_2019 0x142a96b20: fMagicTargetLocationExtraLargeActorRadius. One definition, two functions: its dynamic initializer 0x142a96b20 and its atexit
// destructor 0x142bd5570.
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);
}   // namespace f4m_142bd5570

// @f4 0x142bd55a0
// `dynamic atexit destructor for 'fMagicTargetLocationNormalActorRadius''
namespace f4m_142bd55b0 {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace f4m_142bd55b0
