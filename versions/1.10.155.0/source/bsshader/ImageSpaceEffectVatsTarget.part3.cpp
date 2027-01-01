#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4bce0
// `dynamic initializer for 'fVatsEffectScanlineFrequency''   imagespaceeffectvatstarget.cpp:18
namespace f4m_142b4bcf0 {
// src: PC_PDB_2019 0x142b4bcf0: fVatsEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4bcf0 and its atexit
// destructor 0x142c09430.
SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);
}   // namespace f4m_142b4bcf0
