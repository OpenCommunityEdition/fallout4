#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be5040
// `dynamic atexit destructor for 'fActorAvoidanceDialogRadiusMult''
namespace f4m_142be5050 {
// src: PC_PDB_2019 0x142aae680: fActorAvoidanceDialogRadiusMult. One definition, two functions: its dynamic initializer 0x142aae680 and its atexit
// destructor 0x142be5050.
SettingT<INISettingCollection> fActorAvoidanceDialogRadiusMult("fActorAvoidanceDialogRadiusMult:Pathing", 2.0f);
}   // namespace f4m_142be5050
