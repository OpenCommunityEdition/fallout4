#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSScrapArray.h"

// @f4 0x1429d63f0
// `dynamic initializer for 'bDisableGearedUp''   tesnpc.cpp:370
namespace f4m_1429d6400 {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace f4m_1429d6400

// @f4 0x1429d6450
// `dynamic initializer for 'bWarnWhenReplacingInvalidHeadParts''   tesnpc.cpp:198
namespace f4m_1429d6460 {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace f4m_1429d6460

// @f4 0x1429d64e0
// `dynamic initializer for 'fAttributeClassPrimaryBonus''   tesnpc.cpp:381
namespace f4m_1429d64f0 {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace f4m_1429d64f0

// @f4 0x1429d6550
// `dynamic initializer for 'fAttributeClassSecondaryBonus''   tesnpc.cpp:382
namespace f4m_1429d6560 {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace f4m_1429d6560

// @f4 0x1429d65e0
// `dynamic initializer for 'fDefaultNPCWeightMax''   tesnpc.cpp:200
namespace f4m_1429d65f0 {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace f4m_1429d65f0

// @f4 0x1429d6650
// `dynamic initializer for 'fDefaultNPCWeightMin''   tesnpc.cpp:199
namespace f4m_1429d6660 {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace f4m_1429d6660

// @f4 0x1429d6740
// `dynamic initializer for 'iAVDAutoCalcSkillMax''   tesnpc.cpp:2515
namespace f4m_1429d6750 {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace f4m_1429d6750

// @f4 0x1429d67a0
// `dynamic initializer for 'iAVDSkillStart''   tesnpc.cpp:2518
namespace f4m_1429d67b0 {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace f4m_1429d67b0

// @f4 0x1429d6800
// `dynamic initializer for 'iAVDSkillsLevelUp''   tesnpc.cpp:2516
namespace f4m_1429d6810 {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace f4m_1429d6810

// @f4 0x1429d6860
// `dynamic initializer for 'iAVDhmsLevelUp''   tesnpc.cpp:2517
namespace f4m_1429d6870 {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace f4m_1429d6870

// @f4 0x1429d68c0
// `dynamic initializer for 'iBrowMorphCount''   tesnpc.cpp:194
namespace f4m_1429d68d0 {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace f4m_1429d68d0

// @f4 0x1429d6920
// `dynamic initializer for 'iEyeMorphCount''   tesnpc.cpp:195
namespace f4m_1429d6930 {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace f4m_1429d6930

// @f4 0x1429d6980
// `dynamic initializer for 'iLipMorphCount''   tesnpc.cpp:196
namespace f4m_1429d6990 {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace f4m_1429d6990

// @f4 0x1429d69e0
// `dynamic initializer for 'iNoseMorphCount''   tesnpc.cpp:193
namespace f4m_1429d69f0 {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace f4m_1429d69f0

// @f4 0x142b6e6f0
// `dynamic atexit destructor for 'bDisableGearedUp''
namespace f4m_142b6e700 {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace f4m_142b6e700

// @f4 0x142b6e730
// `dynamic atexit destructor for 'bWarnWhenReplacingInvalidHeadParts''
namespace f4m_142b6e740 {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace f4m_142b6e740

// @f4 0x142b6e780
// `dynamic atexit destructor for 'fAttributeClassPrimaryBonus''
namespace f4m_142b6e790 {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace f4m_142b6e790

// @f4 0x142b6e7c0
// `dynamic atexit destructor for 'fAttributeClassSecondaryBonus''
namespace f4m_142b6e7d0 {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace f4m_142b6e7d0

// @f4 0x142b6e800
// `dynamic atexit destructor for 'fDefaultNPCWeightMax''
namespace f4m_142b6e810 {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace f4m_142b6e810

// @f4 0x142b6e840
// `dynamic atexit destructor for 'fDefaultNPCWeightMin''
namespace f4m_142b6e850 {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace f4m_142b6e850

// @f4 0x142b6e880
// `dynamic atexit destructor for 'iAVDAutoCalcSkillMax''
namespace f4m_142b6e890 {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace f4m_142b6e890

// @f4 0x142b6e8c0
// `dynamic atexit destructor for 'iAVDSkillStart''
namespace f4m_142b6e8d0 {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace f4m_142b6e8d0

// @f4 0x142b6e900
// `dynamic atexit destructor for 'iAVDSkillsLevelUp''
namespace f4m_142b6e910 {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace f4m_142b6e910

// @f4 0x142b6e940
// `dynamic atexit destructor for 'iAVDhmsLevelUp''
namespace f4m_142b6e950 {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace f4m_142b6e950

// @f4 0x142b6e980
// `dynamic atexit destructor for 'iBrowMorphCount''
namespace f4m_142b6e990 {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace f4m_142b6e990

// @f4 0x142b6e9c0
// `dynamic atexit destructor for 'iEyeMorphCount''
namespace f4m_142b6e9d0 {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace f4m_142b6e9d0

// @f4 0x142b6ea00
// `dynamic atexit destructor for 'iLipMorphCount''
namespace f4m_142b6ea10 {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace f4m_142b6ea10

// @f4 0x142b6ea40
// `dynamic atexit destructor for 'iNoseMorphCount''
namespace f4m_142b6ea50 {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace f4m_142b6ea50
