#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac5f90
// `dynamic initializer for 'fTweenCamRotAngle''   tweenmenucamerastate.cpp:17
namespace f4m_142ac5fa0 {
// src: PC_PDB_2019 0x142ac5fa0: fTweenCamRotAngle. One definition, two functions: its dynamic initializer 0x142ac5fa0 and its atexit
// destructor 0x142bf0120.
SettingT<INISettingCollection> fTweenCamRotAngle("fTweenCamRotAngle:Camera", 0.05f);
}   // namespace f4m_142ac5fa0

// @f4 0x142ac6000
// `dynamic initializer for 'fTweenCamRotClosingSpeed''   tweenmenucamerastate.cpp:19
namespace f4m_142ac6010 {
// src: PC_PDB_2019 0x142ac6010: fTweenCamRotClosingSpeed. One definition, two functions: its dynamic initializer 0x142ac6010 and its atexit
// destructor 0x142bf0160.
SettingT<INISettingCollection> fTweenCamRotClosingSpeed("fTweenCamRotClosingSpeed:Camera", 10.0f);
}   // namespace f4m_142ac6010

// @f4 0x142ac6070
// `dynamic initializer for 'fTweenCamRotSpeed''   tweenmenucamerastate.cpp:18
namespace f4m_142ac6080 {
// src: PC_PDB_2019 0x142ac6080: fTweenCamRotSpeed. One definition, two functions: its dynamic initializer 0x142ac6080 and its atexit
// destructor 0x142bf01a0.
SettingT<INISettingCollection> fTweenCamRotSpeed("fTweenCamRotSpeed:Camera", 4.0f);
}   // namespace f4m_142ac6080

// @f4 0x142ac60e0
// `dynamic initializer for 'fTweenCamZoomFOVMod''   tweenmenucamerastate.cpp:20
namespace f4m_142ac60f0 {
// src: PC_PDB_2019 0x142ac60f0: fTweenCamZoomFOVMod. One definition, two functions: its dynamic initializer 0x142ac60f0 and its atexit
// destructor 0x142bf01e0.
SettingT<INISettingCollection> fTweenCamZoomFOVMod("fTweenCamZoomFOVMod:Camera", 10.0f);
}   // namespace f4m_142ac60f0

// @f4 0x142ac6150
// `dynamic initializer for 'fTweenCamZoomSpeed''   tweenmenucamerastate.cpp:21
namespace f4m_142ac6160 {
// src: PC_PDB_2019 0x142ac6160: fTweenCamZoomSpeed. One definition, two functions: its dynamic initializer 0x142ac6160 and its atexit
// destructor 0x142bf0220.
SettingT<INISettingCollection> fTweenCamZoomSpeed("fTweenCamZoomSpeed:Camera", 25.0f);
}   // namespace f4m_142ac6160
