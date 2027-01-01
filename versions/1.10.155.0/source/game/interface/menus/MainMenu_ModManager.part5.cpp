#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x142a862b0
// `dynamic initializer for 'bModShowDownloadInsteadOfInstallLimit''   mainmenu_modmanager.cpp:81
namespace f4m_142a862c0 {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace f4m_142a862c0

// @f4 0x142a86310
// `dynamic initializer for 'bTESTGameDataWait''   mainmenu_modmanager.cpp:67
namespace f4m_142a86320 {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace f4m_142a86320

// @f4 0x142a86450
// `dynamic initializer for 'sBNetDeveloperUsername''   mainmenu_modmanager.cpp:70
namespace f4m_142a86460 {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace f4m_142a86460

// @f4 0x142a864b0
// `dynamic initializer for 'sModsDownloadDirectory''   mainmenu_modmanager.cpp:66
namespace f4m_142a864c0 {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace f4m_142a864c0

// @f4 0x142a86510
// `dynamic initializer for 'sModsInstallDirectory''   mainmenu_modmanager.cpp:68
namespace f4m_142a86520 {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142a86520

// @f4 0x142a865c0
// `dynamic initializer for 'uModLimitRefreshFrameCount''   mainmenu_modmanager.cpp:80
namespace f4m_142a865d0 {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace f4m_142a865d0

// @f4 0x142a86620
// `dynamic initializer for 'uNumFramesBeforeImageRelease''   mainmenu_modmanager.cpp:74
namespace f4m_142a86630 {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace f4m_142a86630

// @f4 0x142bcdf20
// `dynamic atexit destructor for 'bModShowDownloadInsteadOfInstallLimit''
namespace f4m_142bcdf30 {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace f4m_142bcdf30

// @f4 0x142bcdf60
// `dynamic atexit destructor for 'bTESTGameDataWait''
namespace f4m_142bcdf70 {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace f4m_142bcdf70

// @f4 0x142bcdfa0
// `dynamic atexit destructor for 'fEULATimeOutSeconds''
namespace f4m_142bcdfb0 {
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);
}   // namespace f4m_142bcdfb0

// @f4 0x142bcdfe0
// `dynamic atexit destructor for 'fModLimitVisibilityThreshold''
namespace f4m_142bcdff0 {
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
}   // namespace f4m_142bcdff0

// @f4 0x142bce020
// `dynamic atexit destructor for 'sBNetDeveloperUsername''
namespace f4m_142bce030 {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace f4m_142bce030

// @f4 0x142bce060
// `dynamic atexit destructor for 'sModsDownloadDirectory''
namespace f4m_142bce070 {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace f4m_142bce070

// @f4 0x142bce0a0
// `dynamic atexit destructor for 'sModsInstallDirectory''
namespace f4m_142bce0b0 {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142bce0b0

// @f4 0x142bce2c0
// `dynamic atexit destructor for 'uModLimitRefreshFrameCount''
namespace f4m_142bce2d0 {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace f4m_142bce2d0

// @f4 0x142bce300
// `dynamic atexit destructor for 'uNumFramesBeforeImageRelease''
namespace f4m_142bce310 {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace f4m_142bce310
