#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af7710
// `dynamic initializer for 'fHavokWindMultiplier''   bhkworld.cpp:105
namespace f4m_142af7720 {
// src: PC_PDB_2019 0x142af7720: fHavokWindMultiplier. One definition, two functions: its dynamic initializer 0x142af7720 and its atexit
// destructor 0x142bffdb0.
SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
}   // namespace f4m_142af7720

// @f4 0x142af7780
// `dynamic initializer for 'fMaxRandomDelay''   bhkworld.cpp:754
namespace f4m_142af7790 {
// src: PC_PDB_2019 0x142af7790: fMaxRandomDelay. One definition, two functions: its dynamic initializer 0x142af7790 and its atexit
// destructor 0x142bffdf0.
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);
}   // namespace f4m_142af7790

// @f4 0x142af77f0
// `dynamic initializer for 'fMaxWindActionTimingDifference''   bhkworld.cpp:751
namespace f4m_142af7800 {
// src: PC_PDB_2019 0x142af7800: fMaxWindActionTimingDifference. One definition, two functions: its dynamic initializer 0x142af7800 and its atexit
// destructor 0x142bffe30.
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
}   // namespace f4m_142af7800
