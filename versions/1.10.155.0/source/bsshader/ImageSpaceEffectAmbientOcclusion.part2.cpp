#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d030
// `dynamic initializer for 'fAOBlurSigma''   imagespaceeffectambientocclusion.cpp:22
namespace f4m_142b4d040 {
// src: PC_PDB_2019 0x142b4d040: fAOBlurSigma. One definition, two functions: its dynamic initializer 0x142b4d040 and its atexit
// destructor 0x142c0a320.
SettingT<INISettingCollection> fAOBlurSigma("fAOBlurSigma:Display", 1.5f);
}   // namespace f4m_142b4d040

// @f4 0x142b4d0a0
// `dynamic initializer for 'fAOLightingStrength''   imagespaceeffectambientocclusion.cpp:20
namespace f4m_142b4d0b0 {
// src: PC_PDB_2019 0x142b4d0b0: fAOLightingStrength. One definition, two functions: its dynamic initializer 0x142b4d0b0 and its atexit
// destructor 0x142c0a360.
SettingT<INISettingCollection> fAOLightingStrength("fAOLightingStrength:Display", 1.0f);
}   // namespace f4m_142b4d0b0

// @f4 0x142b4d110
// `dynamic initializer for 'fAORadius''   imagespaceeffectambientocclusion.cpp:21
namespace f4m_142b4d120 {
// src: PC_PDB_2019 0x142b4d120: fAORadius. One definition, two functions: its dynamic initializer 0x142b4d120 and its atexit
// destructor 0x142c0a3a0.
SettingT<INISettingCollection> fAORadius("fAORadius:Display", 20.0f);
}   // namespace f4m_142b4d120
