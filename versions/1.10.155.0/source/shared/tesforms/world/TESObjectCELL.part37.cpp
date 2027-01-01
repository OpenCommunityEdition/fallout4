#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "ENUM_FORM_ID.h"
#include <stdio.h>
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "NiTransform.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x1429cc4a0
// `dynamic initializer for 'bAllowPluginPreCalcDataWipe''   tesobjectcell.cpp:189
namespace f4m_1429cc4b0 {
// src: PC_PDB_2019 0x1429cc4b0: bAllowPluginPreCalcDataWipe. One definition, two functions: its dynamic initializer 0x1429cc4b0 and its atexit
// destructor 0x142b69360.
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
}   // namespace f4m_1429cc4b0

// @f4 0x1429cc500
// `dynamic initializer for 'bDefaultCOCPlacement''   tesobjectcell.cpp:208
namespace f4m_1429cc510 {
// src: PC_PDB_2019 0x1429cc510: bDefaultCOCPlacement. One definition, two functions: its dynamic initializer 0x1429cc510 and its atexit
// destructor 0x142b693a0.
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
}   // namespace f4m_1429cc510

// @f4 0x1429cc560
// `dynamic initializer for 'bUseCombinedObjects''   tesobjectcell.cpp:188
namespace f4m_1429cc570 {
// src: PC_PDB_2019 0x1429cc570: bUseCombinedObjects. One definition, two functions: its dynamic initializer 0x1429cc570 and its atexit
// destructor 0x142b693e0.
SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
}   // namespace f4m_1429cc570

// @f4 0x1429cc5c0
// `dynamic initializer for 'bUseMultibounds''   tesobjectcell.cpp:190
namespace f4m_1429cc5d0 {
// src: PC_PDB_2019 0x1429cc5d0: bUseMultibounds. One definition, two functions: its dynamic initializer 0x1429cc5d0 and its atexit
// destructor 0x142b69420.
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
}   // namespace f4m_1429cc5d0

// @f4 0x1429cc640
// `dynamic initializer for 'fFlickeringLightDistance''   tesobjectcell.cpp:202
namespace f4m_1429cc650 {
// src: PC_PDB_2019 0x1429cc650: fFlickeringLightDistance. One definition, two functions: its dynamic initializer 0x1429cc650 and its atexit
// destructor 0x142b69500.
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
}   // namespace f4m_1429cc650

// @f4 0x1429cc730
// `dynamic initializer for 'fSmallObjectSize''   tesobjectcell.cpp:203
namespace f4m_1429cc740 {
// src: PC_PDB_2019 0x1429cc740: fSmallObjectSize. One definition, two functions: its dynamic initializer 0x1429cc740 and its atexit
// destructor 0x142b69540.
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
}   // namespace f4m_1429cc740

// @f4 0x1429cc7a0
// `dynamic initializer for 'iMaxAnimatedRefDelayFrames''   tesobjectcell.cpp:193
namespace f4m_1429cc7b0 {
// src: PC_PDB_2019 0x1429cc7b0: iMaxAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc7b0 and its atexit
// destructor 0x142b69580.
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_1429cc7b0

// @f4 0x1429cc800
// `dynamic initializer for 'iMaxAnimatedRefPhysicsDelayFrames''   tesobjectcell.cpp:194
namespace f4m_1429cc810 {
// src: PC_PDB_2019 0x1429cc810: iMaxAnimatedRefPhysicsDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc810 and its atexit
// destructor 0x142b695c0.
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
}   // namespace f4m_1429cc810

// @f4 0x1429cc860
// `dynamic initializer for 'iMinAnimatedRefDelayFrames''   tesobjectcell.cpp:192
namespace f4m_1429cc870 {
// src: PC_PDB_2019 0x1429cc870: iMinAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc870 and its atexit
// destructor 0x142b69600.
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_1429cc870

// @f4 0x1429cc8c0
// `dynamic initializer for 'iNumCellWorldExtents''   tesobjectcell.cpp:191
namespace f4m_1429cc8d0 {
// src: PC_PDB_2019 0x1429cc8d0: iNumCellWorldExtents. One definition, two functions: its dynamic initializer 0x1429cc8d0 and its atexit
// destructor 0x142b69640.
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
}   // namespace f4m_1429cc8d0

// @f4 0x1429cc9e0
// `dynamic initializer for 'uDefaultCombinedObjectLevelsXY''   tesobjectcell.cpp:14693
namespace f4m_1429cc9f0 {
// src: PC_PDB_2019 0x1429cc9f0: uDefaultCombinedObjectLevelsXY. One definition, two functions: its dynamic initializer 0x1429cc9f0 and its atexit
// destructor 0x142b69700.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
}   // namespace f4m_1429cc9f0

// @f4 0x1429cca40
// `dynamic initializer for 'uDefaultCombinedObjectLevelsZ''   tesobjectcell.cpp:14694
namespace f4m_1429cca50 {
// src: PC_PDB_2019 0x1429cca50: uDefaultCombinedObjectLevelsZ. One definition, two functions: its dynamic initializer 0x1429cca50 and its atexit
// destructor 0x142b69740.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
}   // namespace f4m_1429cca50

// @f4 0x1429ccaa0
// `dynamic initializer for 'uDistantObjectExtraHideDelayMS''   tesobjectcell.cpp:195
namespace f4m_1429ccab0 {
// src: PC_PDB_2019 0x1429ccab0: uDistantObjectExtraHideDelayMS. One definition, two functions: its dynamic initializer 0x1429ccab0 and its atexit
// destructor 0x142b69780.
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
}   // namespace f4m_1429ccab0

// @f4 0x142b69350
// `dynamic atexit destructor for 'bAllowPluginPreCalcDataWipe''
namespace f4m_142b69360 {
// src: PC_PDB_2019 0x1429cc4b0: bAllowPluginPreCalcDataWipe. One definition, two functions: its dynamic initializer 0x1429cc4b0 and its atexit
// destructor 0x142b69360.
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
}   // namespace f4m_142b69360

// @f4 0x142b69390
// `dynamic atexit destructor for 'bDefaultCOCPlacement''
namespace f4m_142b693a0 {
// src: PC_PDB_2019 0x1429cc510: bDefaultCOCPlacement. One definition, two functions: its dynamic initializer 0x1429cc510 and its atexit
// destructor 0x142b693a0.
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
}   // namespace f4m_142b693a0

// @f4 0x142b693d0
// `dynamic atexit destructor for 'bUseCombinedObjects''
namespace f4m_142b693e0 {
// src: PC_PDB_2019 0x1429cc570: bUseCombinedObjects. One definition, two functions: its dynamic initializer 0x1429cc570 and its atexit
// destructor 0x142b693e0.
SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
}   // namespace f4m_142b693e0

// @f4 0x142b69410
// `dynamic atexit destructor for 'bUseMultibounds''
namespace f4m_142b69420 {
// src: PC_PDB_2019 0x1429cc5d0: bUseMultibounds. One definition, two functions: its dynamic initializer 0x1429cc5d0 and its atexit
// destructor 0x142b69420.
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
}   // namespace f4m_142b69420

// @f4 0x142b694f0
// `dynamic atexit destructor for 'fFlickeringLightDistance''
namespace f4m_142b69500 {
// src: PC_PDB_2019 0x1429cc650: fFlickeringLightDistance. One definition, two functions: its dynamic initializer 0x1429cc650 and its atexit
// destructor 0x142b69500.
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
}   // namespace f4m_142b69500

// @f4 0x142b69530
// `dynamic atexit destructor for 'fSmallObjectSize''
namespace f4m_142b69540 {
// src: PC_PDB_2019 0x1429cc740: fSmallObjectSize. One definition, two functions: its dynamic initializer 0x1429cc740 and its atexit
// destructor 0x142b69540.
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
}   // namespace f4m_142b69540

// @f4 0x142b69570
// `dynamic atexit destructor for 'iMaxAnimatedRefDelayFrames''
namespace f4m_142b69580 {
// src: PC_PDB_2019 0x1429cc7b0: iMaxAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc7b0 and its atexit
// destructor 0x142b69580.
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_142b69580

// @f4 0x142b695b0
// `dynamic atexit destructor for 'iMaxAnimatedRefPhysicsDelayFrames''
namespace f4m_142b695c0 {
// src: PC_PDB_2019 0x1429cc810: iMaxAnimatedRefPhysicsDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc810 and its atexit
// destructor 0x142b695c0.
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
}   // namespace f4m_142b695c0

// @f4 0x142b695f0
// `dynamic atexit destructor for 'iMinAnimatedRefDelayFrames''
namespace f4m_142b69600 {
// src: PC_PDB_2019 0x1429cc870: iMinAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc870 and its atexit
// destructor 0x142b69600.
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_142b69600

// @f4 0x142b69630
// `dynamic atexit destructor for 'iNumCellWorldExtents''
namespace f4m_142b69640 {
// src: PC_PDB_2019 0x1429cc8d0: iNumCellWorldExtents. One definition, two functions: its dynamic initializer 0x1429cc8d0 and its atexit
// destructor 0x142b69640.
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
}   // namespace f4m_142b69640

// @f4 0x142b696f0
// `dynamic atexit destructor for 'uDefaultCombinedObjectLevelsXY''
namespace f4m_142b69700 {
// src: PC_PDB_2019 0x1429cc9f0: uDefaultCombinedObjectLevelsXY. One definition, two functions: its dynamic initializer 0x1429cc9f0 and its atexit
// destructor 0x142b69700.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
}   // namespace f4m_142b69700

// @f4 0x142b69730
// `dynamic atexit destructor for 'uDefaultCombinedObjectLevelsZ''
namespace f4m_142b69740 {
// src: PC_PDB_2019 0x1429cca50: uDefaultCombinedObjectLevelsZ. One definition, two functions: its dynamic initializer 0x1429cca50 and its atexit
// destructor 0x142b69740.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
}   // namespace f4m_142b69740

// @f4 0x142b69770
// `dynamic atexit destructor for 'uDistantObjectExtraHideDelayMS''
namespace f4m_142b69780 {
// src: PC_PDB_2019 0x1429ccab0: uDistantObjectExtraHideDelayMS. One definition, two functions: its dynamic initializer 0x1429ccab0 and its atexit
// destructor 0x142b69780.
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
}   // namespace f4m_142b69780
