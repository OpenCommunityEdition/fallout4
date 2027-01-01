#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1429a7a10
// `dynamic initializer for 'fLODBoundRadiusMult''   modelloader.cpp:136
namespace f4m_1429a7a20 {
// src: PC_PDB_2019 0x1429a7a20: fLODBoundRadiusMult. One definition, two functions: its dynamic initializer 0x1429a7a20 and its atexit
// destructor 0x142b55430.
SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
}   // namespace f4m_1429a7a20

// @f4 0x1429a7a80
// `dynamic initializer for 'fLODFadeOutPercent''   modelloader.cpp:137
namespace f4m_1429a7a90 {
// src: PC_PDB_2019 0x1429a7a90: fLODFadeOutPercent. One definition, two functions: its dynamic initializer 0x1429a7a90 and its atexit
// destructor 0x142b55470.
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);
}   // namespace f4m_1429a7a90

// @f4 0x142b55420
// `dynamic atexit destructor for 'fLODBoundRadiusMult''
namespace f4m_142b55430 {
// src: PC_PDB_2019 0x1429a7a20: fLODBoundRadiusMult. One definition, two functions: its dynamic initializer 0x1429a7a20 and its atexit
// destructor 0x142b55430.
SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
}   // namespace f4m_142b55430

// @f4 0x142b55460
// `dynamic atexit destructor for 'fLODFadeOutPercent''
namespace f4m_142b55470 {
// src: PC_PDB_2019 0x1429a7a90: fLODFadeOutPercent. One definition, two functions: its dynamic initializer 0x1429a7a90 and its atexit
// destructor 0x142b55470.
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);
}   // namespace f4m_142b55470
