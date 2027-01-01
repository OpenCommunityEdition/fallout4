#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429af920
// `dynamic initializer for 'bUseAttachRefController''   bsattachrefcontroller.cpp:27
namespace f4m_1429af930 {
// src: PC_PDB_2019 0x1429af930: bUseAttachRefController. One definition, two functions: its dynamic initializer 0x1429af930 and its atexit
// destructor 0x142b59b80.
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);
}   // namespace f4m_1429af930

// @f4 0x142b59b70
// `dynamic atexit destructor for 'bUseAttachRefController''
namespace f4m_142b59b80 {
// src: PC_PDB_2019 0x1429af930: bUseAttachRefController. One definition, two functions: its dynamic initializer 0x1429af930 and its atexit
// destructor 0x142b59b80.
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);
}   // namespace f4m_142b59b80
