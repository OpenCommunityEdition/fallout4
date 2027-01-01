#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4cf90
// `dynamic initializer for 'bHDRinCS''   imagespaceeffecthdr.cpp:34
namespace f4m_142b4cfa0 {
// src: PC_PDB_2019 0x142b4cfa0: bHDRinCS. One definition, two functions: its dynamic initializer 0x142b4cfa0 and its atexit
// destructor 0x142c0a270.
SettingT<INISettingCollection> bHDRinCS("bHDRinCS:Display", false);
}   // namespace f4m_142b4cfa0

// @f4 0x142c0a260
// `dynamic atexit destructor for 'bHDRinCS''
namespace f4m_142c0a270 {
// src: PC_PDB_2019 0x142b4cfa0: bHDRinCS. One definition, two functions: its dynamic initializer 0x142b4cfa0 and its atexit
// destructor 0x142c0a270.
SettingT<INISettingCollection> bHDRinCS("bHDRinCS:Display", false);
}   // namespace f4m_142c0a270
