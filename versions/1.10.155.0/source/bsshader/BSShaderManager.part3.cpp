#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b060
// `dynamic initializer for 'fMipBias''   bsshadermanager.cpp:126
namespace f4m_142b4b070 {
// src: PC_PDB_2019 0x142b4b070: fMipBias. One definition, two functions: its dynamic initializer 0x142b4b070 and its atexit
// destructor 0x142c08ca0.
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
}   // namespace f4m_142b4b070

// @f4 0x142b4b0d0
// `dynamic initializer for 'fTessFactorMaxDistanceScale''   bsshadermanager.cpp:131
namespace f4m_142b4b0e0 {
// src: PC_PDB_2019 0x142b4b0e0: fTessFactorMaxDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b0e0 and its atexit
// destructor 0x142c08ce0.
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);
}   // namespace f4m_142b4b0e0

// @f4 0x142b4b140
// `dynamic initializer for 'fTessFactorMinDistanceScale''   bsshadermanager.cpp:130
namespace f4m_142b4b150 {
// src: PC_PDB_2019 0x142b4b150: fTessFactorMinDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b150 and its atexit
// destructor 0x142c08d20.
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
}   // namespace f4m_142b4b150
