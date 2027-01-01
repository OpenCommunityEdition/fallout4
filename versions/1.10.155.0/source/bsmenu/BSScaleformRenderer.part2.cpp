#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b242d0
// `dynamic initializer for 'bScaleformLargeCacheModeAllowed''   bsscaleformrenderer.cpp:20
namespace f4m_142b242e0 {
// src: PC_PDB_2019 0x142b242e0: bScaleformLargeCacheModeAllowed. One definition, two functions: its dynamic initializer 0x142b242e0 and its atexit
// destructor 0x142c01790.
SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);
}   // namespace f4m_142b242e0

// @f4 0x142c01780
// `dynamic atexit destructor for 'bScaleformLargeCacheModeAllowed''
namespace f4m_142c01790 {
// src: PC_PDB_2019 0x142b242e0: bScaleformLargeCacheModeAllowed. One definition, two functions: its dynamic initializer 0x142b242e0 and its atexit
// destructor 0x142c01790.
SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);
}   // namespace f4m_142c01790
