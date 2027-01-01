#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1429c6820
// `dynamic initializer for 'bAimSights''   tesobjectweap.cpp:125
namespace f4m_1429c6830 {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace f4m_1429c6830

// @f4 0x1429c6880
// `dynamic initializer for 'bForceNPCsUseAmmo''   tesobjectweap.cpp:126
namespace f4m_1429c6890 {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace f4m_1429c6890

// @f4 0x1429c68e0
// `dynamic initializer for 'bLaserSights''   tesobjectweap.cpp:124
namespace f4m_1429c68f0 {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace f4m_1429c68f0

// @f4 0x1429c6940
// `dynamic initializer for 'f1PArrowTiltUpAngle''   tesobjectweap.cpp:127
namespace f4m_1429c6950 {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace f4m_1429c6950

// @f4 0x1429c6a40
// `dynamic initializer for 'fCombatSneak1HAxeMult''   tesobjectweap.cpp:635
namespace f4m_1429c6a50 {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace f4m_1429c6a50

// @f4 0x1429c6ab0
// `dynamic initializer for 'fCombatSneak1HDaggerMult''   tesobjectweap.cpp:634
namespace f4m_1429c6ac0 {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace f4m_1429c6ac0

// @f4 0x1429c6b20
// `dynamic initializer for 'fCombatSneak1HMaceMult''   tesobjectweap.cpp:636
namespace f4m_1429c6b30 {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace f4m_1429c6b30

// @f4 0x1429c6b90
// `dynamic initializer for 'fCombatSneak1HSwordMult''   tesobjectweap.cpp:633
namespace f4m_1429c6ba0 {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace f4m_1429c6ba0

// @f4 0x1429c6c00
// `dynamic initializer for 'fCombatSneak2HAxeMult''   tesobjectweap.cpp:638
namespace f4m_1429c6c10 {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace f4m_1429c6c10

// @f4 0x1429c6d50
// `dynamic initializer for 'fCombatSneakGrenadeMult''   tesobjectweap.cpp:642
namespace f4m_1429c6d60 {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace f4m_1429c6d60

// @f4 0x1429c6dc0
// `dynamic initializer for 'fCombatSneakGunMult''   tesobjectweap.cpp:641
namespace f4m_1429c6dd0 {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace f4m_1429c6dd0

// @f4 0x1429c6e30
// `dynamic initializer for 'fCombatSneakHandMult''   tesobjectweap.cpp:632
namespace f4m_1429c6e40 {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace f4m_1429c6e40

// @f4 0x1429c6ea0
// `dynamic initializer for 'fCombatSneakMineMult''   tesobjectweap.cpp:643
namespace f4m_1429c6eb0 {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace f4m_1429c6eb0

// @f4 0x1429c8a40
// `dynamic initializer for 'fStagger1WeapAR''   tesobjectweap.cpp:2210
namespace f4m_1429c8a50 {
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
}   // namespace f4m_1429c8a50

// @f4 0x1429c8ab0
// `dynamic initializer for 'fStagger2WeapAR''   tesobjectweap.cpp:2211
namespace f4m_1429c8ac0 {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace f4m_1429c8ac0

// @f4 0x1429c8b20
// `dynamic initializer for 'fStaggerBowAR''   tesobjectweap.cpp:2212
namespace f4m_1429c8b30 {
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
}   // namespace f4m_1429c8b30

// @f4 0x142b65740
// `dynamic atexit destructor for 'bAimSights''
namespace f4m_142b65750 {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace f4m_142b65750

// @f4 0x142b65780
// `dynamic atexit destructor for 'bForceNPCsUseAmmo''
namespace f4m_142b65790 {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace f4m_142b65790

// @f4 0x142b657c0
// `dynamic atexit destructor for 'bLaserSights''
namespace f4m_142b657d0 {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace f4m_142b657d0

// @f4 0x142b65800
// `dynamic atexit destructor for 'f1PArrowTiltUpAngle''
namespace f4m_142b65810 {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace f4m_142b65810

// @f4 0x142b65880
// `dynamic atexit destructor for 'fCombatSneak1HAxeMult''
namespace f4m_142b65890 {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace f4m_142b65890

// @f4 0x142b658c0
// `dynamic atexit destructor for 'fCombatSneak1HDaggerMult''
namespace f4m_142b658d0 {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace f4m_142b658d0

// @f4 0x142b65900
// `dynamic atexit destructor for 'fCombatSneak1HMaceMult''
namespace f4m_142b65910 {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace f4m_142b65910

// @f4 0x142b65940
// `dynamic atexit destructor for 'fCombatSneak1HSwordMult''
namespace f4m_142b65950 {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace f4m_142b65950

// @f4 0x142b65980
// `dynamic atexit destructor for 'fCombatSneak2HAxeMult''
namespace f4m_142b65990 {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace f4m_142b65990

// @f4 0x142b659c0
// `dynamic atexit destructor for 'fCombatSneak2HSwordMult''
namespace f4m_142b659d0 {
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
}   // namespace f4m_142b659d0

// @f4 0x142b65a00
// `dynamic atexit destructor for 'fCombatSneakBowMult''
namespace f4m_142b65a10 {
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
}   // namespace f4m_142b65a10

// @f4 0x142b65a40
// `dynamic atexit destructor for 'fCombatSneakGrenadeMult''
namespace f4m_142b65a50 {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace f4m_142b65a50

// @f4 0x142b65a80
// `dynamic atexit destructor for 'fCombatSneakGunMult''
namespace f4m_142b65a90 {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace f4m_142b65a90

// @f4 0x142b65ac0
// `dynamic atexit destructor for 'fCombatSneakHandMult''
namespace f4m_142b65ad0 {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace f4m_142b65ad0

// @f4 0x142b65b00
// `dynamic atexit destructor for 'fCombatSneakMineMult''
namespace f4m_142b65b10 {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace f4m_142b65b10

// @f4 0x142b66a80
// `dynamic atexit destructor for 'fStagger1WeapAR''
namespace f4m_142b66a90 {
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
}   // namespace f4m_142b66a90

// @f4 0x142b66ac0
// `dynamic atexit destructor for 'fStagger2WeapAR''
namespace f4m_142b66ad0 {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace f4m_142b66ad0

// @f4 0x142b66b00
// `dynamic atexit destructor for 'fStaggerBowAR''
namespace f4m_142b66b10 {
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
}   // namespace f4m_142b66b10
