#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <cstdint>
#include "TESObjectREFR.h"

// @f4 0x1429a6060
// `dynamic initializer for 'iMaxAttachedArrows''   extradatalist.cpp:15793
namespace f4m_1429a6070 {
// src: PC_PDB_2019 0x1429a6070: iMaxAttachedArrows. One definition, two functions: its dynamic initializer 0x1429a6070 and its atexit
// destructor 0x142b54400.
SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
}   // namespace f4m_1429a6070

// @f4 0x142b543f0
// `dynamic atexit destructor for 'iMaxAttachedArrows''
namespace f4m_142b54400 {
// src: PC_PDB_2019 0x1429a6070: iMaxAttachedArrows. One definition, two functions: its dynamic initializer 0x1429a6070 and its atexit
// destructor 0x142b54400.
SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
}   // namespace f4m_142b54400
