#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x1429ac8a0
// `dynamic initializer for 'bUseOptimizedTextureLoading''   tesmodel.cpp:59
namespace f4m_1429ac8b0 {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace f4m_1429ac8b0

// @f4 0x1429ac900
// `dynamic initializer for 'bWarnOnMissingFileEntry''   tesmodel.cpp:58
namespace f4m_1429ac910 {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace f4m_1429ac910

// @f4 0x142b58160
// `dynamic atexit destructor for 'bUseOptimizedTextureLoading''
namespace f4m_142b58170 {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace f4m_142b58170

// @f4 0x142b581a0
// `dynamic atexit destructor for 'bWarnOnMissingFileEntry''
namespace f4m_142b581b0 {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace f4m_142b581b0
