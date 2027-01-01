#include "f4_common.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "MemoryManager.h"
#include <cstring>
#include "BSTArray.h"

// @f4 0x1429abf10
// `dynamic initializer for 'bBackgroundLoadVMData''   tesform.cpp:2013
namespace f4m_1429abf20 {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace f4m_1429abf20

// @f4 0x142b57cc0
// `dynamic atexit destructor for 'bBackgroundLoadVMData''
namespace f4m_142b57cd0 {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace f4m_142b57cd0
