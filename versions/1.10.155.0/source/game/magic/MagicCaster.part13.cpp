#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a96b10
// `dynamic initializer for 'fMagicTargetLocationExtraLargeActorRadius''   magiccaster.cpp:598
namespace f4m_142a96b20 {
// src: PC_PDB_2019 0x142a96b20: fMagicTargetLocationExtraLargeActorRadius. One definition, two functions: its dynamic initializer 0x142a96b20 and its atexit
// destructor 0x142bd5570.
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);
}   // namespace f4m_142a96b20
