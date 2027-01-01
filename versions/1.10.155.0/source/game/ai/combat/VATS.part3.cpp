#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x142ab6570
// `dynamic initializer for 'bVATSAllowNoKill''   vats.cpp:143
namespace f4m_142ab6580 {
// src: PC_PDB_2019 0x142ab6580: bVATSAllowNoKill. One definition, two functions: its dynamic initializer 0x142ab6580 and its atexit
// destructor 0x142be9340.
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
}   // namespace f4m_142ab6580

// @f4 0x142ab65d0
// `dynamic initializer for 'bVATSCriticalDeathPlayback''   vats.cpp:147
namespace f4m_142ab65e0 {
// src: PC_PDB_2019 0x142ab65e0: bVATSCriticalDeathPlayback. One definition, two functions: its dynamic initializer 0x142ab65e0 and its atexit
// destructor 0x142be9380.
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
}   // namespace f4m_142ab65e0

// @f4 0x142ab6630
// `dynamic initializer for 'bVATSDisable''   vats.cpp:140
namespace f4m_142ab6640 {
// src: PC_PDB_2019 0x142ab6640: bVATSDisable. One definition, two functions: its dynamic initializer 0x142ab6640 and its atexit
// destructor 0x142be93c0.
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
}   // namespace f4m_142ab6640

// @f4 0x142ab6690
// `dynamic initializer for 'bVATSForceRanged''   vats.cpp:141
namespace f4m_142ab66a0 {
// src: PC_PDB_2019 0x142ab66a0: bVATSForceRanged. One definition, two functions: its dynamic initializer 0x142ab66a0 and its atexit
// destructor 0x142be9400.
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
}   // namespace f4m_142ab66a0

// @f4 0x142ab66f0
// `dynamic initializer for 'bVATSIgnoreProjectileTest''   vats.cpp:144
namespace f4m_142ab6700 {
// src: PC_PDB_2019 0x142ab6700: bVATSIgnoreProjectileTest. One definition, two functions: its dynamic initializer 0x142ab6700 and its atexit
// destructor 0x142be9440.
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
}   // namespace f4m_142ab6700

// @f4 0x142ab6750
// `dynamic initializer for 'bVATSMultipleCombatants''   vats.cpp:142
namespace f4m_142ab6760 {
// src: PC_PDB_2019 0x142ab6760: bVATSMultipleCombatants. One definition, two functions: its dynamic initializer 0x142ab6760 and its atexit
// destructor 0x142be9480.
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
}   // namespace f4m_142ab6760

// @f4 0x142ab67b0
// `dynamic initializer for 'bVATSPlayerDeath''   vats.cpp:146
namespace f4m_142ab67c0 {
// src: PC_PDB_2019 0x142ab67c0: bVATSPlayerDeath. One definition, two functions: its dynamic initializer 0x142ab67c0 and its atexit
// destructor 0x142be94c0.
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
}   // namespace f4m_142ab67c0

// @f4 0x142ab6810
// `dynamic initializer for 'bVATSRangedSelective''   vats.cpp:145
namespace f4m_142ab6820 {
// src: PC_PDB_2019 0x142ab6820: bVATSRangedSelective. One definition, two functions: its dynamic initializer 0x142ab6820 and its atexit
// destructor 0x142be9500.
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
}   // namespace f4m_142ab6820

// @f4 0x142ab6870
// `dynamic initializer for 'bVatsDebug''   vats.cpp:176
namespace f4m_142ab6880 {
// src: PC_PDB_2019 0x142ab6880: bVatsDebug. One definition, two functions: its dynamic initializer 0x142ab6880 and its atexit
// destructor 0x142be9540.
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
}   // namespace f4m_142ab6880

// @f4 0x142ab69e0
// `dynamic initializer for 'fVATSCastingAfterKillDelay''   vats.cpp:173
namespace f4m_142ab69f0 {
// src: PC_PDB_2019 0x142ab69f0: fVATSCastingAfterKillDelay. One definition, two functions: its dynamic initializer 0x142ab69f0 and its atexit
// destructor 0x142be95c0.
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
}   // namespace f4m_142ab69f0

// @f4 0x142ab6a50
// `dynamic initializer for 'fVATSKillMoveEnd''   vats.cpp:170
namespace f4m_142ab6a60 {
// src: PC_PDB_2019 0x142ab6a60: fVATSKillMoveEnd. One definition, two functions: its dynamic initializer 0x142ab6a60 and its atexit
// destructor 0x142be9600.
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
}   // namespace f4m_142ab6a60

// @f4 0x142ab6ac0
// `dynamic initializer for 'fVATSLightAngle''   vats.cpp:156
namespace f4m_142ab6ad0 {
// src: PC_PDB_2019 0x142ab6ad0: fVATSLightAngle. One definition, two functions: its dynamic initializer 0x142ab6ad0 and its atexit
// destructor 0x142be9640.
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
}   // namespace f4m_142ab6ad0

// @f4 0x142ab6b30
// `dynamic initializer for 'fVATSLightDistance''   vats.cpp:159
namespace f4m_142ab6b40 {
// src: PC_PDB_2019 0x142ab6b40: fVATSLightDistance. One definition, two functions: its dynamic initializer 0x142ab6b40 and its atexit
// destructor 0x142be9680.
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
}   // namespace f4m_142ab6b40

// @f4 0x142ab6c80
// `dynamic initializer for 'fVATSLightLevelMin''   vats.cpp:150
namespace f4m_142ab6c90 {
// src: PC_PDB_2019 0x142ab6c90: fVATSLightLevelMin. One definition, two functions: its dynamic initializer 0x142ab6c90 and its atexit
// destructor 0x142be9740.
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
}   // namespace f4m_142ab6c90

// @f4 0x142ab71c0
// `dynamic initializer for 'fVatsLightColorB''   vats.cpp:167
namespace f4m_142ab71d0 {
// src: PC_PDB_2019 0x142ab71d0: fVatsLightColorB. One definition, two functions: its dynamic initializer 0x142ab71d0 and its atexit
// destructor 0x142be9a40.
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
}   // namespace f4m_142ab71d0

// @f4 0x142ab7230
// `dynamic initializer for 'fVatsLightColorG''   vats.cpp:166
namespace f4m_142ab7240 {
// src: PC_PDB_2019 0x142ab7240: fVatsLightColorG. One definition, two functions: its dynamic initializer 0x142ab7240 and its atexit
// destructor 0x142be9a80.
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
}   // namespace f4m_142ab7240

// @f4 0x142be9330
// `dynamic atexit destructor for 'bVATSAllowNoKill''
namespace f4m_142be9340 {
// src: PC_PDB_2019 0x142ab6580: bVATSAllowNoKill. One definition, two functions: its dynamic initializer 0x142ab6580 and its atexit
// destructor 0x142be9340.
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
}   // namespace f4m_142be9340

// @f4 0x142be9370
// `dynamic atexit destructor for 'bVATSCriticalDeathPlayback''
namespace f4m_142be9380 {
// src: PC_PDB_2019 0x142ab65e0: bVATSCriticalDeathPlayback. One definition, two functions: its dynamic initializer 0x142ab65e0 and its atexit
// destructor 0x142be9380.
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
}   // namespace f4m_142be9380

// @f4 0x142be93b0
// `dynamic atexit destructor for 'bVATSDisable''
namespace f4m_142be93c0 {
// src: PC_PDB_2019 0x142ab6640: bVATSDisable. One definition, two functions: its dynamic initializer 0x142ab6640 and its atexit
// destructor 0x142be93c0.
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
}   // namespace f4m_142be93c0

// @f4 0x142be93f0
// `dynamic atexit destructor for 'bVATSForceRanged''
namespace f4m_142be9400 {
// src: PC_PDB_2019 0x142ab66a0: bVATSForceRanged. One definition, two functions: its dynamic initializer 0x142ab66a0 and its atexit
// destructor 0x142be9400.
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
}   // namespace f4m_142be9400

// @f4 0x142be9430
// `dynamic atexit destructor for 'bVATSIgnoreProjectileTest''
namespace f4m_142be9440 {
// src: PC_PDB_2019 0x142ab6700: bVATSIgnoreProjectileTest. One definition, two functions: its dynamic initializer 0x142ab6700 and its atexit
// destructor 0x142be9440.
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
}   // namespace f4m_142be9440

// @f4 0x142be9470
// `dynamic atexit destructor for 'bVATSMultipleCombatants''
namespace f4m_142be9480 {
// src: PC_PDB_2019 0x142ab6760: bVATSMultipleCombatants. One definition, two functions: its dynamic initializer 0x142ab6760 and its atexit
// destructor 0x142be9480.
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
}   // namespace f4m_142be9480

// @f4 0x142be94b0
// `dynamic atexit destructor for 'bVATSPlayerDeath''
namespace f4m_142be94c0 {
// src: PC_PDB_2019 0x142ab67c0: bVATSPlayerDeath. One definition, two functions: its dynamic initializer 0x142ab67c0 and its atexit
// destructor 0x142be94c0.
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
}   // namespace f4m_142be94c0

// @f4 0x142be94f0
// `dynamic atexit destructor for 'bVATSRangedSelective''
namespace f4m_142be9500 {
// src: PC_PDB_2019 0x142ab6820: bVATSRangedSelective. One definition, two functions: its dynamic initializer 0x142ab6820 and its atexit
// destructor 0x142be9500.
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
}   // namespace f4m_142be9500

// @f4 0x142be9530
// `dynamic atexit destructor for 'bVatsDebug''
namespace f4m_142be9540 {
// src: PC_PDB_2019 0x142ab6880: bVatsDebug. One definition, two functions: its dynamic initializer 0x142ab6880 and its atexit
// destructor 0x142be9540.
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
}   // namespace f4m_142be9540

// @f4 0x142be9570
// `dynamic atexit destructor for 'fVATSAttackTimeSecMin''
namespace f4m_142be9580 {
// src: PC_PDB_2019 0x142ab6980: fVATSAttackTimeSecMin. One definition, two functions: its dynamic initializer 0x142ab6980 and its atexit
// destructor 0x142be9580.
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);
}   // namespace f4m_142be9580

// @f4 0x142be95b0
// `dynamic atexit destructor for 'fVATSCastingAfterKillDelay''
namespace f4m_142be95c0 {
// src: PC_PDB_2019 0x142ab69f0: fVATSCastingAfterKillDelay. One definition, two functions: its dynamic initializer 0x142ab69f0 and its atexit
// destructor 0x142be95c0.
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
}   // namespace f4m_142be95c0

// @f4 0x142be95f0
// `dynamic atexit destructor for 'fVATSKillMoveEnd''
namespace f4m_142be9600 {
// src: PC_PDB_2019 0x142ab6a60: fVATSKillMoveEnd. One definition, two functions: its dynamic initializer 0x142ab6a60 and its atexit
// destructor 0x142be9600.
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
}   // namespace f4m_142be9600

// @f4 0x142be9630
// `dynamic atexit destructor for 'fVATSLightAngle''
namespace f4m_142be9640 {
// src: PC_PDB_2019 0x142ab6ad0: fVATSLightAngle. One definition, two functions: its dynamic initializer 0x142ab6ad0 and its atexit
// destructor 0x142be9640.
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
}   // namespace f4m_142be9640

// @f4 0x142be9670
// `dynamic atexit destructor for 'fVATSLightDistance''
namespace f4m_142be9680 {
// src: PC_PDB_2019 0x142ab6b40: fVATSLightDistance. One definition, two functions: its dynamic initializer 0x142ab6b40 and its atexit
// destructor 0x142be9680.
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
}   // namespace f4m_142be9680

// @f4 0x142be96b0
// `dynamic atexit destructor for 'fVATSLightElevation''
namespace f4m_142be96c0 {
// src: PC_PDB_2019 0x142ab6bb0: fVATSLightElevation. One definition, two functions: its dynamic initializer 0x142ab6bb0 and its atexit
// destructor 0x142be96c0.
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);
}   // namespace f4m_142be96c0

// @f4 0x142be96f0
// `dynamic atexit destructor for 'fVATSLightLevelMax''
namespace f4m_142be9700 {
// src: PC_PDB_2019 0x142ab6c20: fVATSLightLevelMax. One definition, two functions: its dynamic initializer 0x142ab6c20 and its atexit
// destructor 0x142be9700.
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);
}   // namespace f4m_142be9700

// @f4 0x142be9730
// `dynamic atexit destructor for 'fVATSLightLevelMin''
namespace f4m_142be9740 {
// src: PC_PDB_2019 0x142ab6c90: fVATSLightLevelMin. One definition, two functions: its dynamic initializer 0x142ab6c90 and its atexit
// destructor 0x142be9740.
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
}   // namespace f4m_142be9740

// @f4 0x142be9770
// `dynamic atexit destructor for 'fVATSPathGenTimeMax''
namespace f4m_142be9780 {
// src: PC_PDB_2019 0x142ab6d00: fVATSPathGenTimeMax. One definition, two functions: its dynamic initializer 0x142ab6d00 and its atexit
// destructor 0x142be9780.
SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);
}   // namespace f4m_142be9780

// @f4 0x142be97b0
// `dynamic atexit destructor for 'fVATSProjectileHide3DAngleDeg''
namespace f4m_142be97c0 {
// src: PC_PDB_2019 0x142ab6d70: fVATSProjectileHide3DAngleDeg. One definition, two functions: its dynamic initializer 0x142ab6d70 and its atexit
// destructor 0x142be97c0.
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);
}   // namespace f4m_142be97c0

// @f4 0x142be97f0
// `dynamic atexit destructor for 'fVATSProjectileMissLimitDeg''
namespace f4m_142be9800 {
// src: PC_PDB_2019 0x142ab6de0: fVATSProjectileMissLimitDeg. One definition, two functions: its dynamic initializer 0x142ab6de0 and its atexit
// destructor 0x142be9800.
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);
}   // namespace f4m_142be9800

// @f4 0x142be9830
// `dynamic atexit destructor for 'fVATSRangedLongDistance''
namespace f4m_142be9840 {
// src: PC_PDB_2019 0x142ab6e50: fVATSRangedLongDistance. One definition, two functions: its dynamic initializer 0x142ab6e50 and its atexit
// destructor 0x142be9840.
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);
}   // namespace f4m_142be9840

// @f4 0x142be9870
// `dynamic atexit destructor for 'fVATSRangedLowHealthPercent''
namespace f4m_142be9880 {
// src: PC_PDB_2019 0x142ab6ec0: fVATSRangedLowHealthPercent. One definition, two functions: its dynamic initializer 0x142ab6ec0 and its atexit
// destructor 0x142be9880.
SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);
}   // namespace f4m_142be9880

// @f4 0x142be98b0
// `dynamic atexit destructor for 'fVATSRangedPercentMin''
namespace f4m_142be98c0 {
// src: PC_PDB_2019 0x142ab6f30: fVATSRangedPercentMin. One definition, two functions: its dynamic initializer 0x142ab6f30 and its atexit
// destructor 0x142be98c0.
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);
}   // namespace f4m_142be98c0

// @f4 0x142be98f0
// `dynamic atexit destructor for 'fVATSRangedPercentSneakKill''
namespace f4m_142be9900 {
// src: PC_PDB_2019 0x142ab6fa0: fVATSRangedPercentSneakKill. One definition, two functions: its dynamic initializer 0x142ab6fa0 and its atexit
// destructor 0x142be9900.
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);
}   // namespace f4m_142be9900

// @f4 0x142be9930
// `dynamic atexit destructor for 'fVATSRangedPercentTargetNoThreat''
namespace f4m_142be9940 {
// src: PC_PDB_2019 0x142ab7010: fVATSRangedPercentTargetNoThreat. One definition, two functions: its dynamic initializer 0x142ab7010 and its atexit
// destructor 0x142be9940.
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);
}   // namespace f4m_142be9940

// @f4 0x142be9970
// `dynamic atexit destructor for 'fVATSRangedTargetLowLevelMult''
namespace f4m_142be9980 {
// src: PC_PDB_2019 0x142ab7080: fVATSRangedTargetLowLevelMult. One definition, two functions: its dynamic initializer 0x142ab7080 and its atexit
// destructor 0x142be9980.
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);
}   // namespace f4m_142be9980

// @f4 0x142be99b0
// `dynamic atexit destructor for 'fVATSReloadMinTimeMult''
namespace f4m_142be99c0 {
// src: PC_PDB_2019 0x142ab70f0: fVATSReloadMinTimeMult. One definition, two functions: its dynamic initializer 0x142ab70f0 and its atexit
// destructor 0x142be99c0.
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);
}   // namespace f4m_142be99c0

// @f4 0x142be99f0
// `dynamic atexit destructor for 'fVATSSightedEnterSec''
namespace f4m_142be9a00 {
// src: PC_PDB_2019 0x142ab7160: fVATSSightedEnterSec. One definition, two functions: its dynamic initializer 0x142ab7160 and its atexit
// destructor 0x142be9a00.
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);
}   // namespace f4m_142be9a00

// @f4 0x142be9a30
// `dynamic atexit destructor for 'fVatsLightColorB''
namespace f4m_142be9a40 {
// src: PC_PDB_2019 0x142ab71d0: fVatsLightColorB. One definition, two functions: its dynamic initializer 0x142ab71d0 and its atexit
// destructor 0x142be9a40.
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
}   // namespace f4m_142be9a40

// @f4 0x142be9a70
// `dynamic atexit destructor for 'fVatsLightColorG''
namespace f4m_142be9a80 {
// src: PC_PDB_2019 0x142ab7240: fVatsLightColorG. One definition, two functions: its dynamic initializer 0x142ab7240 and its atexit
// destructor 0x142be9a80.
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
}   // namespace f4m_142be9a80

// @f4 0x142be9ab0
// `dynamic atexit destructor for 'fVatsLightColorR''
namespace f4m_142be9ac0 {
// src: PC_PDB_2019 0x142ab72b0: fVatsLightColorR. One definition, two functions: its dynamic initializer 0x142ab72b0 and its atexit
// destructor 0x142be9ac0.
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
}   // namespace f4m_142be9ac0
