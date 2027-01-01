#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a78c70
// `dynamic initializer for 'fCompMarkerY''   hudcompassmarker.cpp:29
namespace f4m_142a78c80 {
// src: PC_PDB_2019 0x142a78c80: fCompMarkerY. One definition, two functions: its dynamic initializer 0x142a78c80 and its atexit
// destructor 0x142bc8350.
SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);
}   // namespace f4m_142a78c80

// @f4 0x142a78ce0
// `dynamic initializer for 'fCompassViewAngleMultiplier''   hudcompassmarker.cpp:32
namespace f4m_142a78cf0 {
// src: PC_PDB_2019 0x142a78cf0: fCompassViewAngleMultiplier. One definition, two functions: its dynamic initializer 0x142a78cf0 and its atexit
// destructor 0x142bc8390.
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);
}   // namespace f4m_142a78cf0
