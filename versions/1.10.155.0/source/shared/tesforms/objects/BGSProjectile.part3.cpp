#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c2360
// `dynamic initializer for 'fArrowWobbleAmplitude''   bgsprojectile.cpp:155
namespace f4m_1429c2370 {
// src: PC_PDB_2019 0x1429c2370: fArrowWobbleAmplitude. One definition, two functions: its dynamic initializer 0x1429c2370 and its atexit
// destructor 0x142b634a0.
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);
}   // namespace f4m_1429c2370
