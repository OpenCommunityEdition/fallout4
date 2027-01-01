#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab3560
// `dynamic initializer for 'fKnockdownTargetMagnitude''   animationeventhandlers.cpp:138
namespace f4m_142ab3570 {
// src: PC_PDB_2019 0x142ab3570: fKnockdownTargetMagnitude. One definition, two functions: its dynamic initializer 0x142ab3570 and its atexit
// destructor 0x142be7480.
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);
}   // namespace f4m_142ab3570
