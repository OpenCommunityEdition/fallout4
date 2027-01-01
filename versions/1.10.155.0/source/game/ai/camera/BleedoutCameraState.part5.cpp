#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x142ac2a90
// `dynamic initializer for 'sDeathCameraEffect''   bleedoutcamerastate.cpp:30
namespace f4m_142ac2aa0 {
// src: PC_PDB_2019 0x142ac2aa0: sDeathCameraEffect. One definition, two functions: its dynamic initializer 0x142ac2aa0 and its atexit
// destructor 0x142bee630.
SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");
}   // namespace f4m_142ac2aa0

// @f4 0x142bee620
// `dynamic atexit destructor for 'sDeathCameraEffect''
namespace f4m_142bee630 {
// src: PC_PDB_2019 0x142ac2aa0: sDeathCameraEffect. One definition, two functions: its dynamic initializer 0x142ac2aa0 and its atexit
// destructor 0x142bee630.
SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");
}   // namespace f4m_142bee630
