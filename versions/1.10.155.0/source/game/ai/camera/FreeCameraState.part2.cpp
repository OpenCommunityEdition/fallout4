#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac3620
// `dynamic initializer for 'fFreeCameraRotationSpeed_G''   freecamerastate.cpp:31
namespace f4m_142ac3630 {
// src: PC_PDB_2019 0x142ac3630: fFreeCameraRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3630 and its atexit
// destructor 0x142beebc0.
SettingT<INISettingCollection> fFreeCameraRotationSpeed_G("fFreeCameraRotationSpeed:Camera", 3.0f);
}   // namespace f4m_142ac3630

// @f4 0x142ac3690
// `dynamic initializer for 'fFreeCameraRunSpeed_G''   freecamerastate.cpp:32
namespace f4m_142ac36a0 {
// src: PC_PDB_2019 0x142ac36a0: fFreeCameraRunSpeed_G. One definition, two functions: its dynamic initializer 0x142ac36a0 and its atexit
// destructor 0x142beec00.
SettingT<INISettingCollection> fFreeCameraRunSpeed_G("fFreeCameraRunSpeed:Camera", 2.0f);
}   // namespace f4m_142ac36a0

// @f4 0x142ac3700
// `dynamic initializer for 'fFreeCameraTranslationSpeed_G''   freecamerastate.cpp:30
namespace f4m_142ac3710 {
// src: PC_PDB_2019 0x142ac3710: fFreeCameraTranslationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3710 and its atexit
// destructor 0x142beec40.
SettingT<INISettingCollection> fFreeCameraTranslationSpeed_G("fFreeCameraTranslationSpeed:Camera", 20.0f);
}   // namespace f4m_142ac3710

// @f4 0x142ac3770
// `dynamic initializer for 'fFreeCameraTriggerDeadzone_G''   freecamerastate.cpp:33
namespace f4m_142ac3780 {
// src: PC_PDB_2019 0x142ac3780: fFreeCameraTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142ac3780 and its atexit
// destructor 0x142beec80.
SettingT<INISettingCollection> fFreeCameraTriggerDeadzone_G("fFreeCameraTriggerDeadzone:Camera", 0.1f);
}   // namespace f4m_142ac3780
