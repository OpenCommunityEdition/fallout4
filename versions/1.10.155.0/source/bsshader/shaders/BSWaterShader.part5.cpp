#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c0aeb0
// `dynamic atexit destructor for 'fWaterBlurRatio''
namespace f4m_142c0aec0 {
// src: PC_PDB_2019 0x142b4e390: fWaterBlurRatio. One definition, two functions: its dynamic initializer 0x142b4e390 and its atexit
// destructor 0x142c0aec0.
SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);
}   // namespace f4m_142c0aec0
