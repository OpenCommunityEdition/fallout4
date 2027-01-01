#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a642c0
// `dynamic initializer for 'fWeaponBloodAlphaToRGBScale''   bstempeffectweaponblood.cpp:28
namespace f4m_142a642d0 {
// src: PC_PDB_2019 0x142a642d0: fWeaponBloodAlphaToRGBScale. One definition, two functions: its dynamic initializer 0x142a642d0 and its atexit
// destructor 0x142bbd5f0.
SettingT<GameSettingCollection> fWeaponBloodAlphaToRGBScale("fWeaponBloodAlphaToRGBScale", 0.85f);
}   // namespace f4m_142a642d0

// @f4 0x142a64330
// `dynamic initializer for 'fWeaponBloodFadeDuration''   bstempeffectweaponblood.cpp:26
namespace f4m_142a64340 {
// src: PC_PDB_2019 0x142a64340: fWeaponBloodFadeDuration. One definition, two functions: its dynamic initializer 0x142a64340 and its atexit
// destructor 0x142bbd630.
SettingT<GameSettingCollection> fWeaponBloodFadeDuration("fWeaponBloodFadeDuration", 2.0f);
}   // namespace f4m_142a64340

// @f4 0x142a643a0
// `dynamic initializer for 'fWeaponBloodFalloffThreshold''   bstempeffectweaponblood.cpp:27
namespace f4m_142a643b0 {
// src: PC_PDB_2019 0x142a643b0: fWeaponBloodFalloffThreshold. One definition, two functions: its dynamic initializer 0x142a643b0 and its atexit
// destructor 0x142bbd670.
SettingT<GameSettingCollection> fWeaponBloodFalloffThreshold("fWeaponBloodFalloffThreshold", 0.3f);
}   // namespace f4m_142a643b0

// @f4 0x142a64410
// `dynamic initializer for 'fWeaponBloodLifetime''   bstempeffectweaponblood.cpp:25
namespace f4m_142a64420 {
// src: PC_PDB_2019 0x142a64420: fWeaponBloodLifetime. One definition, two functions: its dynamic initializer 0x142a64420 and its atexit
// destructor 0x142bbd6b0.
SettingT<GameSettingCollection> fWeaponBloodLifetime("fWeaponBloodLifetime", 10.0f);
}   // namespace f4m_142a64420
