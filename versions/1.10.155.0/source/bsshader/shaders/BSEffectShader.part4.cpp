#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c0ae10
// `dynamic atexit destructor for 'fPipboyScreenGlassDepth_PowerArmor''
namespace f4m_142c0ae20 {
// src: PC_PDB_2019 0x142b4e250: fPipboyScreenGlassDepth_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e250 and its atexit
// destructor 0x142c0ae20.
SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);
}   // namespace f4m_142c0ae20

// @f4 0x142c0ae50
// `dynamic atexit destructor for 'fPipboyScreenGlassRefractStrength_PowerArmor''
namespace f4m_142c0ae60 {
// src: PC_PDB_2019 0x142b4e2c0: fPipboyScreenGlassRefractStrength_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e2c0 and its atexit
// destructor 0x142c0ae60.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);
}   // namespace f4m_142c0ae60
