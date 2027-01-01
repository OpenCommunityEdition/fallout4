#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9f0e0
// `dynamic initializer for 'fDDUpdateBudgetMS''   deferreddeleter.cpp:37
namespace f4m_142a9f0f0 {
// src: PC_PDB_2019 0x142a9f0f0: fDDUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142a9f0f0 and its atexit
// destructor 0x142bd9670.
SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);
}   // namespace f4m_142a9f0f0
