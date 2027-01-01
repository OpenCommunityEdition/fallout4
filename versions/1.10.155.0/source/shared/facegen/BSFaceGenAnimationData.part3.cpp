#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a51b70
// `dynamic initializer for 'bBlendPCapEmotions''   bsfacegenanimationdata.cpp:84
namespace f4m_142a51b80 {
// src: PC_PDB_2019 0x142a51b80: bBlendPCapEmotions. One definition, two functions: its dynamic initializer 0x142a51b80 and its atexit
// destructor 0x142bb6290.
SettingT<INISettingCollection> bBlendPCapEmotions("bBlendPCapEmotions:Dialogue", false);
}   // namespace f4m_142a51b80

// @f4 0x142a52520
// `dynamic initializer for 'fEyeLeftRightMaximumAngleDegrees''   bsfacegenanimationdata.cpp:52
namespace f4m_142a52530 {
// src: PC_PDB_2019 0x142a52530: fEyeLeftRightMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52530 and its atexit
// destructor 0x142bb6810.
SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees("fEyeLeftRightMaximumAngleDegrees", 45.0f);
}   // namespace f4m_142a52530

// @f4 0x142a52750
// `dynamic initializer for 'fEyeMaxTimeOnTargetBeforeSaccade''   bsfacegenanimationdata.cpp:58
namespace f4m_142a52760 {
// src: PC_PDB_2019 0x142a52760: fEyeMaxTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52760 and its atexit
// destructor 0x142bb6950.
SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade("fEyeMaxTimeOnTargetBeforeSaccade", 2.0f);
}   // namespace f4m_142a52760

// @f4 0x142a527c0
// `dynamic initializer for 'fEyeMinTimeOnSaccadeBeforeTransition''   bsfacegenanimationdata.cpp:59
namespace f4m_142a527d0 {
// src: PC_PDB_2019 0x142a527d0: fEyeMinTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a527d0 and its atexit
// destructor 0x142bb6990.
SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition("fEyeMinTimeOnSaccadeBeforeTransition", 0.6f);
}   // namespace f4m_142a527d0

// @f4 0x142a528a0
// `dynamic initializer for 'fEyeProjectionDistance''   bsfacegenanimationdata.cpp:78
namespace f4m_142a528b0 {
// src: PC_PDB_2019 0x142a528b0: fEyeProjectionDistance. One definition, two functions: its dynamic initializer 0x142a528b0 and its atexit
// destructor 0x142bb6a10.
SettingT<GameSettingCollection> fEyeProjectionDistance("fEyeProjectionDistance", 300.0f);
}   // namespace f4m_142a528b0

// @f4 0x142a52a60
// `dynamic initializer for 'fEyeUpDownOffsetAtNeutralTexCoords''   bsfacegenanimationdata.cpp:51
namespace f4m_142a52a70 {
// src: PC_PDB_2019 0x142a52a70: fEyeUpDownOffsetAtNeutralTexCoords. One definition, two functions: its dynamic initializer 0x142a52a70 and its atexit
// destructor 0x142bb6b10.
SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords("fEyeUpDownOffsetAtNeutralTexCoords", 0.0f);
}   // namespace f4m_142a52a70

// @f4 0x142a52ad0
// `dynamic initializer for 'fEyeUpMaximumAngleDegrees''   bsfacegenanimationdata.cpp:49
namespace f4m_142a52ae0 {
// src: PC_PDB_2019 0x142a52ae0: fEyeUpMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52ae0 and its atexit
// destructor 0x142bb6b50.
SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees("fEyeUpMaximumAngleDegrees", 20.0f);
}   // namespace f4m_142a52ae0

// @f4 0x142a52bb0
// `dynamic initializer for 'fEyeUpMaximumTexCoordOffset''   bsfacegenanimationdata.cpp:46
namespace f4m_142a52bc0 {
// src: PC_PDB_2019 0x142a52bc0: fEyeUpMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52bc0 and its atexit
// destructor 0x142bb6bd0.
SettingT<GameSettingCollection> fEyeUpMaximumTexCoordOffset("fEyeUpMaximumTexCoordOffset", 0.08f);
}   // namespace f4m_142a52bc0

// @f4 0x142bb6280
// `dynamic atexit destructor for 'bBlendPCapEmotions''
namespace f4m_142bb6290 {
// src: PC_PDB_2019 0x142a51b80: bBlendPCapEmotions. One definition, two functions: its dynamic initializer 0x142a51b80 and its atexit
// destructor 0x142bb6290.
SettingT<INISettingCollection> bBlendPCapEmotions("bBlendPCapEmotions:Dialogue", false);
}   // namespace f4m_142bb6290

// @f4 0x142bb6580
// `dynamic atexit destructor for 'fEyeAnimDownMaxTexCoordOffset''
namespace f4m_142bb6590 {
// src: PC_PDB_2019 0x142a520d0: fEyeAnimDownMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a520d0 and its atexit
// destructor 0x142bb6590.
SettingT<GameSettingCollection> fEyeAnimDownMaxTexCoordOffset("fEyeAnimDownMaxTexCoordOffset", -0.1f);
}   // namespace f4m_142bb6590

// @f4 0x142bb65c0
// `dynamic atexit destructor for 'fEyeAnimLeftRightMaxTexCoordOffset''
namespace f4m_142bb65d0 {
// src: PC_PDB_2019 0x142a52140: fEyeAnimLeftRightMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52140 and its atexit
// destructor 0x142bb65d0.
SettingT<GameSettingCollection> fEyeAnimLeftRightMaxTexCoordOffset("fEyeAnimLeftRightMaxTexCoordOffset", 0.2f);
}   // namespace f4m_142bb65d0

// @f4 0x142bb6600
// `dynamic atexit destructor for 'fEyeAnimUpMaxTexCoordOffset''
namespace f4m_142bb6610 {
// src: PC_PDB_2019 0x142a521b0: fEyeAnimUpMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a521b0 and its atexit
// destructor 0x142bb6610.
SettingT<GameSettingCollection> fEyeAnimUpMaxTexCoordOffset("fEyeAnimUpMaxTexCoordOffset", 0.1f);
}   // namespace f4m_142bb6610

// @f4 0x142bb6640
// `dynamic atexit destructor for 'fEyeDownMaximumAngleDegrees''
namespace f4m_142bb6650 {
// src: PC_PDB_2019 0x142a52220: fEyeDownMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52220 and its atexit
// destructor 0x142bb6650.
SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees("fEyeDownMaximumAngleDegrees", -24.0f);
}   // namespace f4m_142bb6650

// @f4 0x142bb6680
// `dynamic atexit destructor for 'fEyeDownMaximumSaccadeCoordOffset''
namespace f4m_142bb6690 {
// src: PC_PDB_2019 0x142a52290: fEyeDownMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52290 and its atexit
// destructor 0x142bb6690.
SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset("fEyeDownMaximumSaccadeCoordOffset", -0.03f);
}   // namespace f4m_142bb6690

// @f4 0x142bb66c0
// `dynamic atexit destructor for 'fEyeDownMaximumTexCoordOffset''
namespace f4m_142bb66d0 {
// src: PC_PDB_2019 0x142a52300: fEyeDownMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52300 and its atexit
// destructor 0x142bb66d0.
SettingT<GameSettingCollection> fEyeDownMaximumTexCoordOffset("fEyeDownMaximumTexCoordOffset", -0.1f);
}   // namespace f4m_142bb66d0

// @f4 0x142bb6700
// `dynamic atexit destructor for 'fEyeDownReleaseOnExtents''
namespace f4m_142bb6710 {
// src: PC_PDB_2019 0x142a52370: fEyeDownReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52370 and its atexit
// destructor 0x142bb6710.
SettingT<GameSettingCollection> fEyeDownReleaseOnExtents("fEyeDownReleaseOnExtents", -0.08f);
}   // namespace f4m_142bb6710

// @f4 0x142bb6740
// `dynamic atexit destructor for 'fEyeForceBlinkMaxTime''
namespace f4m_142bb6750 {
// src: PC_PDB_2019 0x142a523e0: fEyeForceBlinkMaxTime. One definition, two functions: its dynamic initializer 0x142a523e0 and its atexit
// destructor 0x142bb6750.
SettingT<GameSettingCollection> fEyeForceBlinkMaxTime("fEyeForceBlinkMaxTime", 6.0f);
}   // namespace f4m_142bb6750

// @f4 0x142bb6780
// `dynamic atexit destructor for 'fEyeForceBlinkMinTexCoordOffset''
namespace f4m_142bb6790 {
// src: PC_PDB_2019 0x142a52450: fEyeForceBlinkMinTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52450 and its atexit
// destructor 0x142bb6790.
SettingT<GameSettingCollection> fEyeForceBlinkMinTexCoordOffset("fEyeForceBlinkMinTexCoordOffset", 0.04f);
}   // namespace f4m_142bb6790

// @f4 0x142bb67c0
// `dynamic atexit destructor for 'fEyeHoldTimeDuringSpeaking''
namespace f4m_142bb67d0 {
// src: PC_PDB_2019 0x142a524c0: fEyeHoldTimeDuringSpeaking. One definition, two functions: its dynamic initializer 0x142a524c0 and its atexit
// destructor 0x142bb67d0.
SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking("fEyeHoldTimeDuringSpeaking", 3.5f);
}   // namespace f4m_142bb67d0

// @f4 0x142bb6800
// `dynamic atexit destructor for 'fEyeLeftRightMaximumAngleDegrees''
namespace f4m_142bb6810 {
// src: PC_PDB_2019 0x142a52530: fEyeLeftRightMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52530 and its atexit
// destructor 0x142bb6810.
SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees("fEyeLeftRightMaximumAngleDegrees", 45.0f);
}   // namespace f4m_142bb6810

// @f4 0x142bb6840
// `dynamic atexit destructor for 'fEyeLeftRightMaximumSaccadeCoordOffset''
namespace f4m_142bb6850 {
// src: PC_PDB_2019 0x142a525a0: fEyeLeftRightMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a525a0 and its atexit
// destructor 0x142bb6850.
SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset("fEyeLeftRightMaximumSaccadeCoordOffset", 0.07f);
}   // namespace f4m_142bb6850

// @f4 0x142bb6880
// `dynamic atexit destructor for 'fEyeLeftRightMaximumTexCoordOffset''
namespace f4m_142bb6890 {
// src: PC_PDB_2019 0x142a52610: fEyeLeftRightMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52610 and its atexit
// destructor 0x142bb6890.
SettingT<GameSettingCollection> fEyeLeftRightMaximumTexCoordOffset("fEyeLeftRightMaximumTexCoordOffset", 0.2f);
}   // namespace f4m_142bb6890

// @f4 0x142bb68c0
// `dynamic atexit destructor for 'fEyeLeftRightReleaseOnExtents''
namespace f4m_142bb68d0 {
// src: PC_PDB_2019 0x142a52680: fEyeLeftRightReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52680 and its atexit
// destructor 0x142bb68d0.
SettingT<GameSettingCollection> fEyeLeftRightReleaseOnExtents("fEyeLeftRightReleaseOnExtents", 0.16f);
}   // namespace f4m_142bb68d0

// @f4 0x142bb6900
// `dynamic atexit destructor for 'fEyeMaxTimeOnSaccadeBeforeTransition''
namespace f4m_142bb6910 {
// src: PC_PDB_2019 0x142a526f0: fEyeMaxTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a526f0 and its atexit
// destructor 0x142bb6910.
SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition("fEyeMaxTimeOnSaccadeBeforeTransition", 0.9f);
}   // namespace f4m_142bb6910

// @f4 0x142bb6940
// `dynamic atexit destructor for 'fEyeMaxTimeOnTargetBeforeSaccade''
namespace f4m_142bb6950 {
// src: PC_PDB_2019 0x142a52760: fEyeMaxTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52760 and its atexit
// destructor 0x142bb6950.
SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade("fEyeMaxTimeOnTargetBeforeSaccade", 2.0f);
}   // namespace f4m_142bb6950

// @f4 0x142bb6980
// `dynamic atexit destructor for 'fEyeMinTimeOnSaccadeBeforeTransition''
namespace f4m_142bb6990 {
// src: PC_PDB_2019 0x142a527d0: fEyeMinTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a527d0 and its atexit
// destructor 0x142bb6990.
SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition("fEyeMinTimeOnSaccadeBeforeTransition", 0.6f);
}   // namespace f4m_142bb6990

// @f4 0x142bb69c0
// `dynamic atexit destructor for 'fEyeMinTimeOnTargetBeforeSaccade''
namespace f4m_142bb69d0 {
// src: PC_PDB_2019 0x142a52840: fEyeMinTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52840 and its atexit
// destructor 0x142bb69d0.
SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade("fEyeMinTimeOnTargetBeforeSaccade", 1.2f);
}   // namespace f4m_142bb69d0

// @f4 0x142bb6a00
// `dynamic atexit destructor for 'fEyeProjectionDistance''
namespace f4m_142bb6a10 {
// src: PC_PDB_2019 0x142a528b0: fEyeProjectionDistance. One definition, two functions: its dynamic initializer 0x142a528b0 and its atexit
// destructor 0x142bb6a10.
SettingT<GameSettingCollection> fEyeProjectionDistance("fEyeProjectionDistance", 300.0f);
}   // namespace f4m_142bb6a10

// @f4 0x142bb6a40
// `dynamic atexit destructor for 'fEyeProjectionMult''
namespace f4m_142bb6a50 {
// src: PC_PDB_2019 0x142a52920: fEyeProjectionMult. One definition, two functions: its dynamic initializer 0x142a52920 and its atexit
// destructor 0x142bb6a50.
SettingT<GameSettingCollection> fEyeProjectionMult("fEyeProjectionMult", 0.25f);
}   // namespace f4m_142bb6a50

// @f4 0x142bb6a80
// `dynamic atexit destructor for 'fEyeTrackTimeToDiscomfort''
namespace f4m_142bb6a90 {
// src: PC_PDB_2019 0x142a52990: fEyeTrackTimeToDiscomfort. One definition, two functions: its dynamic initializer 0x142a52990 and its atexit
// destructor 0x142bb6a90.
SettingT<GameSettingCollection> fEyeTrackTimeToDiscomfort("fEyeTrackTimeToDiscomfort", 0.25f);
}   // namespace f4m_142bb6a90

// @f4 0x142bb6ac0
// `dynamic atexit destructor for 'fEyeTrackTimeToRestAfterDiscomfort''
namespace f4m_142bb6ad0 {
// src: PC_PDB_2019 0x142a52a00: fEyeTrackTimeToRestAfterDiscomfort. One definition, two functions: its dynamic initializer 0x142a52a00 and its atexit
// destructor 0x142bb6ad0.
SettingT<GameSettingCollection> fEyeTrackTimeToRestAfterDiscomfort("fEyeTrackTimeToRestAfterDiscomfort", 0.5f);
}   // namespace f4m_142bb6ad0

// @f4 0x142bb6b00
// `dynamic atexit destructor for 'fEyeUpDownOffsetAtNeutralTexCoords''
namespace f4m_142bb6b10 {
// src: PC_PDB_2019 0x142a52a70: fEyeUpDownOffsetAtNeutralTexCoords. One definition, two functions: its dynamic initializer 0x142a52a70 and its atexit
// destructor 0x142bb6b10.
SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords("fEyeUpDownOffsetAtNeutralTexCoords", 0.0f);
}   // namespace f4m_142bb6b10

// @f4 0x142bb6b40
// `dynamic atexit destructor for 'fEyeUpMaximumAngleDegrees''
namespace f4m_142bb6b50 {
// src: PC_PDB_2019 0x142a52ae0: fEyeUpMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52ae0 and its atexit
// destructor 0x142bb6b50.
SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees("fEyeUpMaximumAngleDegrees", 20.0f);
}   // namespace f4m_142bb6b50

// @f4 0x142bb6b80
// `dynamic atexit destructor for 'fEyeUpMaximumSaccadeCoordOffset''
namespace f4m_142bb6b90 {
// src: PC_PDB_2019 0x142a52b50: fEyeUpMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52b50 and its atexit
// destructor 0x142bb6b90.
SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset("fEyeUpMaximumSaccadeCoordOffset", 0.0f);
}   // namespace f4m_142bb6b90

// @f4 0x142bb6bc0
// `dynamic atexit destructor for 'fEyeUpMaximumTexCoordOffset''
namespace f4m_142bb6bd0 {
// src: PC_PDB_2019 0x142a52bc0: fEyeUpMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52bc0 and its atexit
// destructor 0x142bb6bd0.
SettingT<GameSettingCollection> fEyeUpMaximumTexCoordOffset("fEyeUpMaximumTexCoordOffset", 0.08f);
}   // namespace f4m_142bb6bd0

// @f4 0x142bb6c00
// `dynamic atexit destructor for 'fEyeUpReleaseOnExtents''
namespace f4m_142bb6c10 {
// src: PC_PDB_2019 0x142a52c30: fEyeUpReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52c30 and its atexit
// destructor 0x142bb6c10.
SettingT<GameSettingCollection> fEyeUpReleaseOnExtents("fEyeUpReleaseOnExtents", 0.07f);
}   // namespace f4m_142bb6c10

// @f4 0x142bb6cc0
// `dynamic atexit destructor for 'fMaxEyeSaccadePerSecondTexCoords''
namespace f4m_142bb6cd0 {
// src: PC_PDB_2019 0x142a52dc0: fMaxEyeSaccadePerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52dc0 and its atexit
// destructor 0x142bb6cd0.
SettingT<GameSettingCollection> fMaxEyeSaccadePerSecondTexCoords("fMaxEyeSaccadePerSecondTexCoords", 1.6f);
}   // namespace f4m_142bb6cd0

// @f4 0x142bb6d00
// `dynamic atexit destructor for 'fMaxLeftRightEyeMovementPerSecondTexCoords''
namespace f4m_142bb6d10 {
// src: PC_PDB_2019 0x142a52e30: fMaxLeftRightEyeMovementPerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52e30 and its atexit
// destructor 0x142bb6d10.
SettingT<GameSettingCollection> fMaxLeftRightEyeMovementPerSecondTexCoords("fMaxLeftRightEyeMovementPerSecondTexCoords", 2.0f);
}   // namespace f4m_142bb6d10
