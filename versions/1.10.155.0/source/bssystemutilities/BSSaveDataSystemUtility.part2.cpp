#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b50840
// `dynamic initializer for 'iWarningMinimumDiskSpaceSize''   bssavedatasystemutility.cpp:13
namespace f4m_142b50850 {
// src: PC_PDB_2019 0x142b50850: iWarningMinimumDiskSpaceSize. One definition, two functions: its dynamic initializer 0x142b50850 and its atexit
// destructor 0x142c0bd60.
SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);
}   // namespace f4m_142b50850

// @f4 0x142c0bd50
// `dynamic atexit destructor for 'iWarningMinimumDiskSpaceSize''
namespace f4m_142c0bd60 {
// src: PC_PDB_2019 0x142b50850: iWarningMinimumDiskSpaceSize. One definition, two functions: its dynamic initializer 0x142b50850 and its atexit
// destructor 0x142c0bd60.
SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);
}   // namespace f4m_142c0bd60
