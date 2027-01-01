#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab0300
// `dynamic initializer for 'FirstToThirdPersonAngularScalarSC''   playercontrols.cpp:137
namespace f4m_142ab0310 {
// src: PC_PDB_2019 0x142ab0310: FirstToThirdPersonAngularScalarSC. One definition, two functions: its dynamic initializer 0x142ab0310 and its atexit
// destructor 0x142be58e0.
SettingT<INISettingCollection> FirstToThirdPersonAngularScalarSC("fFirstToThirdPersonAngularScalar:Controls", 4.0f);
}   // namespace f4m_142ab0310

// @f4 0x142ab0390
// `dynamic initializer for 'MaxAngleToConsiderFullInputSC''   playercontrols.cpp:136
namespace f4m_142ab03a0 {
// src: PC_PDB_2019 0x142ab03a0: MaxAngleToConsiderFullInputSC. One definition, two functions: its dynamic initializer 0x142ab03a0 and its atexit
// destructor 0x142be5930.
SettingT<INISettingCollection> MaxAngleToConsiderFullInputSC("fMaxAngleToConsiderFullInput:Controls", 60.0f);
}   // namespace f4m_142ab03a0

// @f4 0x142ab0580
// `dynamic initializer for 'fAlternateFurnitureExitDelayS''   playercontrols.cpp:141
namespace f4m_142ab0590 {
// src: PC_PDB_2019 0x142ab0590: fAlternateFurnitureExitDelayS. One definition, two functions: its dynamic initializer 0x142ab0590 and its atexit
// destructor 0x142be5bd0.
SettingT<INISettingCollection> fAlternateFurnitureExitDelayS("fAlternateFurnitureExitDelay:Controls", 0.4f);
}   // namespace f4m_142ab0590

// @f4 0x142ab0680
// `dynamic initializer for 'fDualCastChordTime''   playercontrols.cpp:145
namespace f4m_142ab0690 {
// src: PC_PDB_2019 0x142ab0690: fDualCastChordTime. One definition, two functions: its dynamic initializer 0x142ab0690 and its atexit
// destructor 0x142be5c50.
SettingT<INISettingCollection> fDualCastChordTime("fDualCastChordTime:Controls", 0.05f);
}   // namespace f4m_142ab0690

// @f4 0x142ab06f0
// `dynamic initializer for 'fEnterWorkshopDelay''   playercontrols.cpp:132
namespace f4m_142ab0700 {
// src: PC_PDB_2019 0x142ab0700: fEnterWorkshopDelay. One definition, two functions: its dynamic initializer 0x142ab0700 and its atexit
// destructor 0x142be5c90.
SettingT<INISettingCollection> fEnterWorkshopDelay("fEnterWorkshopDelay:Controls", 1.5f);
}   // namespace f4m_142ab0700

// @f4 0x142ab0760
// `dynamic initializer for 'fGamepadHeadingSensitivityDefault''   playercontrols.cpp:96
namespace f4m_142ab0770 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fGamepadHeadingSensitivityDefault();
extern "C" uint8_t fGamepadHeadingSensitivityDefault_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab0770() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fGamepadHeadingSensitivityDefault_f);
    etMemContextS = prev;
    atexit_f(destroy_fGamepadHeadingSensitivityDefault);
}
}   // namespace f4m_142ab0770

// @f4 0x142ab0850
// `dynamic initializer for 'fGamepadLookAccelPitchMult''   playercontrols.cpp:112
namespace f4m_142ab0860 {
// src: PC_PDB_2019 0x142ab0860: fGamepadLookAccelPitchMult. One definition, two functions: its dynamic initializer 0x142ab0860 and its atexit
// destructor 0x142be5d50.
SettingT<INISettingCollection> fGamepadLookAccelPitchMult("fGamepadLookAccelPitchMult:Controls", 3.0f);
}   // namespace f4m_142ab0860

// @f4 0x142ab08c0
// `dynamic initializer for 'fGamepadLookAccelSec''   playercontrols.cpp:110
namespace f4m_142ab08d0 {
// src: PC_PDB_2019 0x142ab08d0: fGamepadLookAccelSec. One definition, two functions: its dynamic initializer 0x142ab08d0 and its atexit
// destructor 0x142be5d90.
SettingT<INISettingCollection> fGamepadLookAccelSec("fGamepadLookAccelSec:Controls", 1.1f);
}   // namespace f4m_142ab08d0

// @f4 0x142ab0930
// `dynamic initializer for 'fGamepadLookAccelYawMult''   playercontrols.cpp:111
namespace f4m_142ab0940 {
// src: PC_PDB_2019 0x142ab0940: fGamepadLookAccelYawMult. One definition, two functions: its dynamic initializer 0x142ab0940 and its atexit
// destructor 0x142be5dd0.
SettingT<INISettingCollection> fGamepadLookAccelYawMult("fGamepadLookAccelYawMult:Controls", 3.0f);
}   // namespace f4m_142ab0940

// @f4 0x142ab09a0
// `dynamic initializer for 'fGamepadLookMaxRotationSpring''   playercontrols.cpp:124
namespace f4m_142ab09b0 {
// src: PC_PDB_2019 0x142ab09b0: fGamepadLookMaxRotationSpring. One definition, two functions: its dynamic initializer 0x142ab09b0 and its atexit
// destructor 0x142be5e10.
SettingT<INISettingCollection> fGamepadLookMaxRotationSpring("fGamepadLookMaxRotationSpring:Controls", 20.0f);
}   // namespace f4m_142ab09b0

// @f4 0x142ab0a10
// `dynamic initializer for 'fGamepadLookMultExponent''   playercontrols.cpp:120
namespace f4m_142ab0a20 {
// src: PC_PDB_2019 0x142ab0a20: fGamepadLookMultExponent. One definition, two functions: its dynamic initializer 0x142ab0a20 and its atexit
// destructor 0x142be5e50.
SettingT<INISettingCollection> fGamepadLookMultExponent("fGamepadLookMultExponent:Controls", 0.0f);
}   // namespace f4m_142ab0a20

// @f4 0x142ab0a80
// `dynamic initializer for 'fHorseHeadingMovementMult_G''   playercontrols.cpp:129
namespace f4m_142ab0a90 {
// src: PC_PDB_2019 0x142ab0a90: fHorseHeadingMovementMult_G. One definition, two functions: its dynamic initializer 0x142ab0a90 and its atexit
// destructor 0x142be5e90.
SettingT<INISettingCollection> fHorseHeadingMovementMult_G("fHorseHeadingMovementMult:Controls", 0.75f);
}   // namespace f4m_142ab0a90

// @f4 0x142ab0af0
// `dynamic initializer for 'fInitialPowerAttackDelay_G''   playercontrols.cpp:82
namespace f4m_142ab0b00 {
// src: PC_PDB_2019 0x142ab0b00: fInitialPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b00 and its atexit
// destructor 0x142be5ed0.
SettingT<INISettingCollection> fInitialPowerAttackDelay_G("fInitialPowerAttackDelay:Controls", 0.3f);
}   // namespace f4m_142ab0b00

// @f4 0x142ab0b60
// `dynamic initializer for 'fInitialPowerBashDelay_G''   playercontrols.cpp:86
namespace f4m_142ab0b70 {
// src: PC_PDB_2019 0x142ab0b70: fInitialPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b70 and its atexit
// destructor 0x142be5f10.
SettingT<INISettingCollection> fInitialPowerBashDelay_G("fInitialPowerBashDelay:Controls", 0.3f);
}   // namespace f4m_142ab0b70

// @f4 0x142ab0bd0
// `dynamic initializer for 'fLookCurveSensitivityThreshold_G''   playercontrols.cpp:454
namespace f4m_142ab0be0 {
// src: PC_PDB_2019 0x142ab0be0: fLookCurveSensitivityThreshold_G. One definition, two functions: its dynamic initializer 0x142ab0be0 and its atexit
// destructor 0x142be5f50.
SettingT<INISettingCollection> fLookCurveSensitivityThreshold_G("fLookCurveSensitivityThreshold:Controls", 0.1f);
}   // namespace f4m_142ab0be0

// @f4 0x142ab0c40
// `dynamic initializer for 'fLookGraphCoefficient1''   playercontrols.cpp:104
namespace f4m_142ab0c50 {
// src: PC_PDB_2019 0x142ab0c50: fLookGraphCoefficient1. One definition, two functions: its dynamic initializer 0x142ab0c50 and its atexit
// destructor 0x142be5f90.
SettingT<INISettingCollection> fLookGraphCoefficient1("fLookGraphCoefficient1:Controls", 0.115141f);
}   // namespace f4m_142ab0c50

// @f4 0x142ab0cb0
// `dynamic initializer for 'fLookGraphCoefficient2''   playercontrols.cpp:105
namespace f4m_142ab0cc0 {
// src: PC_PDB_2019 0x142ab0cc0: fLookGraphCoefficient2. One definition, two functions: its dynamic initializer 0x142ab0cc0 and its atexit
// destructor 0x142be5fd0.
SettingT<INISettingCollection> fLookGraphCoefficient2("fLookGraphCoefficient2:Controls", -0.382666f);
}   // namespace f4m_142ab0cc0

// @f4 0x142ab0d20
// `dynamic initializer for 'fLookGraphCoefficient3''   playercontrols.cpp:106
namespace f4m_142ab0d30 {
// src: PC_PDB_2019 0x142ab0d30: fLookGraphCoefficient3. One definition, two functions: its dynamic initializer 0x142ab0d30 and its atexit
// destructor 0x142be6010.
SettingT<INISettingCollection> fLookGraphCoefficient3("fLookGraphCoefficient3:Controls", 2.02865f);
}   // namespace f4m_142ab0d30

// @f4 0x142ab0d90
// `dynamic initializer for 'fLookGraphCoefficient4''   playercontrols.cpp:107
namespace f4m_142ab0da0 {
// src: PC_PDB_2019 0x142ab0da0: fLookGraphCoefficient4. One definition, two functions: its dynamic initializer 0x142ab0da0 and its atexit
// destructor 0x142be6050.
SettingT<INISettingCollection> fLookGraphCoefficient4("fLookGraphCoefficient4:Controls", -0.754499f);
}   // namespace f4m_142ab0da0

// @f4 0x142ab0e00
// `dynamic initializer for 'fLookSnapToAxisStrength_G''   playercontrols.cpp:455
namespace f4m_142ab0e10 {
// src: PC_PDB_2019 0x142ab0e10: fLookSnapToAxisStrength_G. One definition, two functions: its dynamic initializer 0x142ab0e10 and its atexit
// destructor 0x142be6090.
SettingT<INISettingCollection> fLookSnapToAxisStrength_G("fLookSnapToAxisStrength:Controls", 0.15f);
}   // namespace f4m_142ab0e10

// @f4 0x142ab0eb0
// `dynamic initializer for 'fMouseHeadingNormalizeMax''   playercontrols.cpp:127
namespace f4m_142ab0ec0 {
// src: PC_PDB_2019 0x142ab0ec0: fMouseHeadingNormalizeMax. One definition, two functions: its dynamic initializer 0x142ab0ec0 and its atexit
// destructor 0x142be60d0.
SettingT<INISettingCollection> fMouseHeadingNormalizeMax("fMouseHeadingNormalizeMax:Controls", 20.0f);
}   // namespace f4m_142ab0ec0

// @f4 0x142ab0f20
// `dynamic initializer for 'fMouseHeadingSensitivityDefault''   playercontrols.cpp:98
namespace f4m_142ab0f30 {
// src: PC_PDB_2019 0x142ab0f30: fMouseHeadingSensitivityDefault. One definition, two functions: its dynamic initializer 0x142ab0f30 and its atexit
// destructor 0x142be6110.
SettingT<INISettingCollection> fMouseHeadingSensitivityDefault("fMouseHeadingSensitivityDefault:Controls", 0.03f);
}   // namespace f4m_142ab0f30

// @f4 0x142ab0f90
// `dynamic initializer for 'fMouseHeadingSensitivity_G''   playercontrols.cpp:99
namespace f4m_142ab0fa0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMouseHeadingSensitivity_G();
extern "C" uint8_t fMouseHeadingSensitivity_G_f[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INIPrefSetting entry.
// src: reasoned name
void RegisterINIPrefSetting_142ab0fa0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &fMouseHeadingSensitivity_G_f);
    etMemContextS = prev;
    atexit_f(destroy_fMouseHeadingSensitivity_G);
}
}   // namespace f4m_142ab0fa0

// @f4 0x142ab1000
// `dynamic initializer for 'fMouseHeadingXScale''   playercontrols.cpp:100
namespace f4m_142ab1010 {
// src: PC_PDB_2019 0x142ab1010: fMouseHeadingXScale. One definition, two functions: its dynamic initializer 0x142ab1010 and its atexit
// destructor 0x142be6190.
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);
}   // namespace f4m_142ab1010

// @f4 0x142ab1070
// `dynamic initializer for 'fMouseHeadingYScale''   playercontrols.cpp:101
namespace f4m_142ab1080 {
// src: PC_PDB_2019 0x142ab1080: fMouseHeadingYScale. One definition, two functions: its dynamic initializer 0x142ab1080 and its atexit
// destructor 0x142be61d0.
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);
}   // namespace f4m_142ab1080

// @f4 0x142ab10e0
// `dynamic initializer for 'fMovementAxisDeadzone_G''   playercontrols.cpp:80
namespace f4m_142ab10f0 {
// src: PC_PDB_2019 0x142ab10f0: fMovementAxisDeadzone_G. One definition, two functions: its dynamic initializer 0x142ab10f0 and its atexit
// destructor 0x142be6210.
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);
}   // namespace f4m_142ab10f0

// @f4 0x142ab1150
// `dynamic initializer for 'fPowerArmorExitDelay''   playercontrols.cpp:139
namespace f4m_142ab1160 {
// src: PC_PDB_2019 0x142ab1160: fPowerArmorExitDelay. One definition, two functions: its dynamic initializer 0x142ab1160 and its atexit
// destructor 0x142be6250.
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);
}   // namespace f4m_142ab1160

// @f4 0x142ab11c0
// `dynamic initializer for 'fReloadReadyDelay''   playercontrols.cpp:133
namespace f4m_142ab11d0 {
// src: PC_PDB_2019 0x142ab11d0: fReloadReadyDelay. One definition, two functions: its dynamic initializer 0x142ab11d0 and its atexit
// destructor 0x142be6290.
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);
}   // namespace f4m_142ab11d0

// @f4 0x142ab1230
// `dynamic initializer for 'fReverseDirThreshold_G''   playercontrols.cpp:79
namespace f4m_142ab1240 {
// src: PC_PDB_2019 0x142ab1240: fReverseDirThreshold_G. One definition, two functions: its dynamic initializer 0x142ab1240 and its atexit
// destructor 0x142be62d0.
SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);
}   // namespace f4m_142ab1240

// @f4 0x142ab12e0
// `dynamic initializer for 'fSubsequentPowerAttackDelay_G''   playercontrols.cpp:83
namespace f4m_142ab12f0 {
// src: PC_PDB_2019 0x142ab12f0: fSubsequentPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab12f0 and its atexit
// destructor 0x142be6310.
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
}   // namespace f4m_142ab12f0

// @f4 0x142ab1350
// `dynamic initializer for 'fSubsequentPowerBashDelay_G''   playercontrols.cpp:87
namespace f4m_142ab1360 {
// src: PC_PDB_2019 0x142ab1360: fSubsequentPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab1360 and its atexit
// destructor 0x142be6350.
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);
}   // namespace f4m_142ab1360

// @f4 0x142ab13c0
// `dynamic initializer for 'fThrowDelay_G''   playercontrols.cpp:89
namespace f4m_142ab13d0 {
// src: PC_PDB_2019 0x142ab13d0: fThrowDelay_G. One definition, two functions: its dynamic initializer 0x142ab13d0 and its atexit
// destructor 0x142be6390.
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);
}   // namespace f4m_142ab13d0

// @f4 0x142ab1430
// `dynamic initializer for 'fTogglePOVDelay''   playercontrols.cpp:131
namespace f4m_142ab1440 {
// src: PC_PDB_2019 0x142ab1440: fTogglePOVDelay. One definition, two functions: its dynamic initializer 0x142ab1440 and its atexit
// destructor 0x142be63d0.
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);
}   // namespace f4m_142ab1440

// @f4 0x142ab14a0
// `dynamic initializer for 'fTriggerLatchEngagePercent''   playercontrols.cpp:147
namespace f4m_142ab14b0 {
// src: PC_PDB_2019 0x142ab14b0: fTriggerLatchEngagePercent. One definition, two functions: its dynamic initializer 0x142ab14b0 and its atexit
// destructor 0x142be6410.
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);
}   // namespace f4m_142ab14b0

// @f4 0x142ab1510
// `dynamic initializer for 'fTriggerLatchReleasePercent''   playercontrols.cpp:148
namespace f4m_142ab1520 {
// src: PC_PDB_2019 0x142ab1520: fTriggerLatchReleasePercent. One definition, two functions: its dynamic initializer 0x142ab1520 and its atexit
// destructor 0x142be6450.
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);
}   // namespace f4m_142ab1520

// @f4 0x142ab1580
// `dynamic initializer for 'fZKeyDelay''   playercontrols.cpp:130
namespace f4m_142ab1590 {
// src: PC_PDB_2019 0x142ab1590: fZKeyDelay. One definition, two functions: its dynamic initializer 0x142ab1590 and its atexit
// destructor 0x142be6490.
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);
}   // namespace f4m_142ab1590
