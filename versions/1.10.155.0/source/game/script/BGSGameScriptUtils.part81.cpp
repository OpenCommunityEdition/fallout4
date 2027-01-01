#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include <utility>

// @f4 0x142ad5270
// `dynamic initializer for 'sVMTraceStatusOfQuest''   bgsgamescriptutils.cpp:34
namespace f4m_142ad5280 {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace f4m_142ad5280

// @f4 0x142bf7e70
// `dynamic atexit destructor for 'sVMTraceStatusOfQuest''
namespace f4m_142bf7e80 {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace f4m_142bf7e80
