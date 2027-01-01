#include "f4_common.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include "Setting.h"

// @f4 0x142a80d20
// `dynamic initializer for 'uQCInventorySortThreshold''   hudquickcontainerdatamodel.cpp:59
namespace f4m_142a80d30 {
// src: PC_PDB_2019 0x142a80d30: uQCInventorySortThreshold. One definition, two functions: its dynamic initializer 0x142a80d30 and its atexit
// destructor 0x142bcabf0.
SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);
}   // namespace f4m_142a80d30

// @f4 0x142bcabe0
// `dynamic atexit destructor for 'uQCInventorySortThreshold''
namespace f4m_142bcabf0 {
// src: PC_PDB_2019 0x142a80d30: uQCInventorySortThreshold. One definition, two functions: its dynamic initializer 0x142a80d30 and its atexit
// destructor 0x142bcabf0.
SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);
}   // namespace f4m_142bcabf0
