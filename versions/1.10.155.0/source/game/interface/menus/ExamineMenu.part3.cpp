#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <limits.h>
#include "NiExtraData.h"
#include <stdint.h>
#include <string.h>
#include "BaseFormComponent.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"

// @f4 0x142a83800
// `dynamic initializer for 'bShowAllModRanks''   examinemenu.cpp:96
namespace f4m_142a83810 {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace f4m_142a83810

// @f4 0x142a83b90
// `dynamic initializer for 'fInspectModeThumbstickToPanSpeed''   examinemenu.cpp:102
namespace f4m_142a83ba0 {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace f4m_142a83ba0

// @f4 0x142bcc070
// `dynamic atexit destructor for 'bShowAllModRanks''
namespace f4m_142bcc080 {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace f4m_142bcc080

// @f4 0x142bcc0b0
// `dynamic atexit destructor for 'fInspect3DScreenPositionX''
namespace f4m_142bcc0c0 {
// src: PC_PDB_2019 0x142a83890: fInspect3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a83890 and its atexit
// destructor 0x142bcc0c0.
SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142bcc0c0

// @f4 0x142bcc0f0
// `dynamic atexit destructor for 'fInspect3DScreenPositionY''
namespace f4m_142bcc100 {
// src: PC_PDB_2019 0x142a83900: fInspect3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a83900 and its atexit
// destructor 0x142bcc100.
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);
}   // namespace f4m_142bcc100

// @f4 0x142bcc130
// `dynamic atexit destructor for 'fInspectItemScreenScale''
namespace f4m_142bcc140 {
// src: PC_PDB_2019 0x142a83970: fInspectItemScreenScale. One definition, two functions: its dynamic initializer 0x142a83970 and its atexit
// destructor 0x142bcc140.
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142bcc140

// @f4 0x142bcc170
// `dynamic atexit destructor for 'fInspectModeMaxZoomDistance''
namespace f4m_142bcc180 {
// src: PC_PDB_2019 0x142a839e0: fInspectModeMaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a839e0 and its atexit
// destructor 0x142bcc180.
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);
}   // namespace f4m_142bcc180

// @f4 0x142bcc1b0
// `dynamic atexit destructor for 'fInspectModeMinZoomDistance''
namespace f4m_142bcc1c0 {
// src: PC_PDB_2019 0x142a83a50: fInspectModeMinZoomDistance. One definition, two functions: its dynamic initializer 0x142a83a50 and its atexit
// destructor 0x142bcc1c0.
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);
}   // namespace f4m_142bcc1c0

// @f4 0x142bcc1f0
// `dynamic atexit destructor for 'fInspectModePCControlsZoomMultiplier''
namespace f4m_142bcc200 {
// src: PC_PDB_2019 0x142a83ac0: fInspectModePCControlsZoomMultiplier. One definition, two functions: its dynamic initializer 0x142a83ac0 and its atexit
// destructor 0x142bcc200.
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);
}   // namespace f4m_142bcc200

// @f4 0x142bcc230
// `dynamic atexit destructor for 'fInspectModeThumbstickAxisMin''
namespace f4m_142bcc240 {
// src: PC_PDB_2019 0x142a83b30: fInspectModeThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a83b30 and its atexit
// destructor 0x142bcc240.
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142bcc240

// @f4 0x142bcc270
// `dynamic atexit destructor for 'fInspectModeThumbstickToPanSpeed''
namespace f4m_142bcc280 {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace f4m_142bcc280

// @f4 0x142bcc2b0
// `dynamic atexit destructor for 'fInspectModeTriggerRepeatRate''
namespace f4m_142bcc2c0 {
// src: PC_PDB_2019 0x142a83c10: fInspectModeTriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142a83c10 and its atexit
// destructor 0x142bcc2c0.
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142bcc2c0

// @f4 0x142bcc2f0
// `dynamic atexit destructor for 'fInspectModeZoomDelta''
namespace f4m_142bcc300 {
// src: PC_PDB_2019 0x142a83c80: fInspectModeZoomDelta. One definition, two functions: its dynamic initializer 0x142a83c80 and its atexit
// destructor 0x142bcc300.
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
}   // namespace f4m_142bcc300
