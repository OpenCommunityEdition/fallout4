#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4df80
// `dynamic initializer for 'fDensityDistModifier''   imagespaceeffectrainsplash.cpp:39
namespace f4m_142b4df90 {
// src: PC_PDB_2019 0x142b4df90: fDensityDistModifier. One definition, two functions: its dynamic initializer 0x142b4df90 and its atexit
// destructor 0x142c0ac70.
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);
}   // namespace f4m_142b4df90

// @f4 0x142b4dff0
// `dynamic initializer for 'fMaxSplashSize''   imagespaceeffectrainsplash.cpp:38
namespace f4m_142b4e000 {
// src: PC_PDB_2019 0x142b4e000: fMaxSplashSize. One definition, two functions: its dynamic initializer 0x142b4e000 and its atexit
// destructor 0x142c0acb0.
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
}   // namespace f4m_142b4e000

// @f4 0x142b4e060
// `dynamic initializer for 'fMinSplashSize''   imagespaceeffectrainsplash.cpp:37
namespace f4m_142b4e070 {
// src: PC_PDB_2019 0x142b4e070: fMinSplashSize. One definition, two functions: its dynamic initializer 0x142b4e070 and its atexit
// destructor 0x142c0acf0.
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
}   // namespace f4m_142b4e070
