#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aed750
// `dynamic initializer for 'fDirectionalDeadzone''   bsgamepaddevice.cpp:51
namespace f4m_142aed760 {
// src: PC_PDB_2019 0x142aed760: fDirectionalDeadzone. One definition, two functions: its dynamic initializer 0x142aed760 and its atexit
// destructor 0x142bfda10.
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
}   // namespace f4m_142aed760

// @f4 0x142aed910
// `dynamic initializer for 'fRThumbDeadzone_G''   bsgamepaddevice.cpp:29
namespace f4m_142aed920 {
// src: PC_PDB_2019 0x142aed920: fRThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed920 and its atexit
// destructor 0x142bfdb10.
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142aed920

// @f4 0x142aed980
// `dynamic initializer for 'fThumbstickRepeatLong''   bsgamepaddevice.cpp:53
namespace f4m_142aed990 {
// src: PC_PDB_2019 0x142aed990: fThumbstickRepeatLong. One definition, two functions: its dynamic initializer 0x142aed990 and its atexit
// destructor 0x142bfdb50.
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
}   // namespace f4m_142aed990

// @f4 0x142aed9f0
// `dynamic initializer for 'fThumbstickRepeatShort''   bsgamepaddevice.cpp:52
namespace f4m_142aeda00 {
// src: PC_PDB_2019 0x142aeda00: fThumbstickRepeatShort. One definition, two functions: its dynamic initializer 0x142aeda00 and its atexit
// destructor 0x142bfdb90.
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
}   // namespace f4m_142aeda00

// @f4 0x142aeda60
// `dynamic initializer for 'fTriggerDeadzone_G''   bsgamepaddevice.cpp:30
namespace f4m_142aeda70 {
// src: PC_PDB_2019 0x142aeda70: fTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142aeda70 and its atexit
// destructor 0x142bfdbd0.
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
}   // namespace f4m_142aeda70
