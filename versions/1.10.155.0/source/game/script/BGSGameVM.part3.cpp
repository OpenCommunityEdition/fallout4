#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ad5620
// `dynamic initializer for 'fVMExtraTaskletBudgetMS''   bgsgamevm.cpp:63
namespace f4m_142ad5630 {
// src: PC_PDB_2019 0x142ad5630: fVMExtraTaskletBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5630 and its atexit
// destructor 0x142bf8030.
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
}   // namespace f4m_142ad5630

// @f4 0x142ad5690
// `dynamic initializer for 'fVMPostLoadUpdateTimeMS''   bgsgamevm.cpp:64
namespace f4m_142ad56a0 {
// src: PC_PDB_2019 0x142ad56a0: fVMPostLoadUpdateTimeMS. One definition, two functions: its dynamic initializer 0x142ad56a0 and its atexit
// destructor 0x142bf8070.
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
}   // namespace f4m_142ad56a0

// @f4 0x142ad5700
// `dynamic initializer for 'fVMUpdateBudgetMS''   bgsgamevm.cpp:62
namespace f4m_142ad5710 {
// src: PC_PDB_2019 0x142ad5710: fVMUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5710 and its atexit
// destructor 0x142bf80b0.
SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
}   // namespace f4m_142ad5710
