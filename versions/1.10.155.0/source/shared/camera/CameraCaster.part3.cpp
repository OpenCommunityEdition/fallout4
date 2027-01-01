#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6ccb0
// `dynamic initializer for 'fActorFadeOutBoundMax''   cameracaster.cpp:44
namespace f4m_142a6ccc0 {
// src: PC_PDB_2019 0x142a6ccc0: fActorFadeOutBoundMax. One definition, two functions: its dynamic initializer 0x142a6ccc0 and its atexit
// destructor 0x142bc2c60.
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);
}   // namespace f4m_142a6ccc0

// @f4 0x142a6cd20
// `dynamic initializer for 'fActorFadeOutLimit_G''   cameracaster.cpp:43
namespace f4m_142a6cd30 {
// src: PC_PDB_2019 0x142a6cd30: fActorFadeOutLimit_G. One definition, two functions: its dynamic initializer 0x142a6cd30 and its atexit
// destructor 0x142bc2ca0.
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);
}   // namespace f4m_142a6cd30

// @f4 0x142a6cdb0
// `dynamic initializer for 'fCameraCasterFadeSittingRadius''   cameracaster.cpp:42
namespace f4m_142a6cdc0 {
// src: PC_PDB_2019 0x142a6cdc0: fCameraCasterFadeSittingRadius. One definition, two functions: its dynamic initializer 0x142a6cdc0 and its atexit
// destructor 0x142bc2ce0.
SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);
}   // namespace f4m_142a6cdc0

// @f4 0x142a6ce20
// `dynamic initializer for 'fCameraCollisionRigCastLength''   cameracaster.cpp:449
namespace f4m_142a6ce30 {
// src: PC_PDB_2019 0x142a6ce30: fCameraCollisionRigCastLength. One definition, two functions: its dynamic initializer 0x142a6ce30 and its atexit
// destructor 0x142bc2d20.
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);
}   // namespace f4m_142a6ce30

// @f4 0x142a6ce90
// `dynamic initializer for 'fCameraCollisionRigSphereRadius''   cameracaster.cpp:448
namespace f4m_142a6cea0 {
// src: PC_PDB_2019 0x142a6cea0: fCameraCollisionRigSphereRadius. One definition, two functions: its dynamic initializer 0x142a6cea0 and its atexit
// destructor 0x142bc2d60.
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);
}   // namespace f4m_142a6cea0

// @f4 0x142a6cf00
// `dynamic initializer for 'fCameraCollisionRigSpring''   cameracaster.cpp:447
namespace f4m_142a6cf10 {
// src: PC_PDB_2019 0x142a6cf10: fCameraCollisionRigSpring. One definition, two functions: its dynamic initializer 0x142a6cf10 and its atexit
// destructor 0x142bc2da0.
SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
}   // namespace f4m_142a6cf10
