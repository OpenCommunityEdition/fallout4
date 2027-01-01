#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aed7c0
// `dynamic initializer for 'fLThumbDeadzoneMax_G''   bsgamepaddevice.cpp:33
namespace f4m_142aed7d0 {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142aed7d0

// @f4 0x142aed830
// `dynamic initializer for 'fLThumbDeadzone_G''   bsgamepaddevice.cpp:28
namespace f4m_142aed840 {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142aed840

// @f4 0x142aed8a0
// `dynamic initializer for 'fRThumbDeadzoneMax_G''   bsgamepaddevice.cpp:39
namespace f4m_142aed8b0 {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142aed8b0

// @f4 0x142aedad0
// `dynamic initializer for 'uRepeatsUntilShort''   bsgamepaddevice.cpp:54
namespace f4m_142aedae0 {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace f4m_142aedae0

// @f4 0x142bfda00
// `dynamic atexit destructor for 'fDirectionalDeadzone''
namespace f4m_142bfda10 {
// src: PC_PDB_2019 0x142aed760: fDirectionalDeadzone. One definition, two functions: its dynamic initializer 0x142aed760 and its atexit
// destructor 0x142bfda10.
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
}   // namespace f4m_142bfda10

// @f4 0x142bfda40
// `dynamic atexit destructor for 'fLThumbDeadzoneMax_G''
namespace f4m_142bfda50 {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142bfda50

// @f4 0x142bfda80
// `dynamic atexit destructor for 'fLThumbDeadzone_G''
namespace f4m_142bfda90 {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142bfda90

// @f4 0x142bfdac0
// `dynamic atexit destructor for 'fRThumbDeadzoneMax_G''
namespace f4m_142bfdad0 {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142bfdad0

// @f4 0x142bfdb00
// `dynamic atexit destructor for 'fRThumbDeadzone_G''
namespace f4m_142bfdb10 {
// src: PC_PDB_2019 0x142aed920: fRThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed920 and its atexit
// destructor 0x142bfdb10.
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142bfdb10

// @f4 0x142bfdb40
// `dynamic atexit destructor for 'fThumbstickRepeatLong''
namespace f4m_142bfdb50 {
// src: PC_PDB_2019 0x142aed990: fThumbstickRepeatLong. One definition, two functions: its dynamic initializer 0x142aed990 and its atexit
// destructor 0x142bfdb50.
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
}   // namespace f4m_142bfdb50

// @f4 0x142bfdb80
// `dynamic atexit destructor for 'fThumbstickRepeatShort''
namespace f4m_142bfdb90 {
// src: PC_PDB_2019 0x142aeda00: fThumbstickRepeatShort. One definition, two functions: its dynamic initializer 0x142aeda00 and its atexit
// destructor 0x142bfdb90.
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
}   // namespace f4m_142bfdb90

// @f4 0x142bfdbc0
// `dynamic atexit destructor for 'fTriggerDeadzone_G''
namespace f4m_142bfdbd0 {
// src: PC_PDB_2019 0x142aeda70: fTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142aeda70 and its atexit
// destructor 0x142bfdbd0.
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
}   // namespace f4m_142bfdbd0

// @f4 0x142bfdc00
// `dynamic atexit destructor for 'uRepeatsUntilShort''
namespace f4m_142bfdc10 {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace f4m_142bfdc10
