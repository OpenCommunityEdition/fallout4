#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b700
// `dynamic initializer for 'fLensFlareFalloffRange''   bsimagespaceshaderlensflare.cpp:36
namespace f4m_142b4b710 {
// src: PC_PDB_2019 0x142b4b710: fLensFlareFalloffRange. One definition, two functions: its dynamic initializer 0x142b4b710 and its atexit
// destructor 0x142c090d0.
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
}   // namespace f4m_142b4b710
