#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a694a0
// `dynamic initializer for 'fRefractionWaterPlaneBias''   teswater.cpp:179
namespace f4m_142a694b0 {
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);
}   // namespace f4m_142a694b0
