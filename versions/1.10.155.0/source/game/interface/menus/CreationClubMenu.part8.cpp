#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include <functional>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x142a85ba0
// `dynamic initializer for 'fSteamPollInterval''   creationclubmenu.cpp:106
namespace f4m_142a85bb0 {
// src: PC_PDB_2019 0x142a85bb0: fSteamPollInterval. One definition, two functions: its dynamic initializer 0x142a85bb0 and its atexit
// destructor 0x142bcd590.
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
}   // namespace f4m_142a85bb0

// @f4 0x142a85c50
// `dynamic initializer for 'sCClubCancelSoundFile''   creationclubmenu.cpp:75
namespace f4m_142a85c60 {
// src: PC_PDB_2019 0x142a85c60: sCClubCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a85c60 and its atexit
// destructor 0x142bcd5d0.
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
}   // namespace f4m_142a85c60

// @f4 0x142a85cb0
// `dynamic initializer for 'sCClubFocusSoundFile''   creationclubmenu.cpp:76
namespace f4m_142a85cc0 {
// src: PC_PDB_2019 0x142a85cc0: sCClubFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a85cc0 and its atexit
// destructor 0x142bcd610.
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
}   // namespace f4m_142a85cc0

// @f4 0x142a85d10
// `dynamic initializer for 'sCClubOKSoundFile''   creationclubmenu.cpp:74
namespace f4m_142a85d20 {
// src: PC_PDB_2019 0x142a85d20: sCClubOKSoundFile. One definition, two functions: its dynamic initializer 0x142a85d20 and its atexit
// destructor 0x142bcd650.
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
}   // namespace f4m_142a85d20

// @f4 0x142a85d70
// `dynamic initializer for 'sCClubPopupSoundFile''   creationclubmenu.cpp:79
namespace f4m_142a85d80 {
// src: PC_PDB_2019 0x142a85d80: sCClubPopupSoundFile. One definition, two functions: its dynamic initializer 0x142a85d80 and its atexit
// destructor 0x142bcd690.
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
}   // namespace f4m_142a85d80

// @f4 0x142a85dd0
// `dynamic initializer for 'sCClubPurchaseSoundFile''   creationclubmenu.cpp:80
namespace f4m_142a85de0 {
// src: PC_PDB_2019 0x142a85de0: sCClubPurchaseSoundFile. One definition, two functions: its dynamic initializer 0x142a85de0 and its atexit
// destructor 0x142bcd6d0.
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
}   // namespace f4m_142a85de0

// @f4 0x142a85e30
// `dynamic initializer for 'sCClubTabLeftSoundFile''   creationclubmenu.cpp:77
namespace f4m_142a85e40 {
// src: PC_PDB_2019 0x142a85e40: sCClubTabLeftSoundFile. One definition, two functions: its dynamic initializer 0x142a85e40 and its atexit
// destructor 0x142bcd710.
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
}   // namespace f4m_142a85e40

// @f4 0x142a85e90
// `dynamic initializer for 'sCClubTabRightSoundFile''   creationclubmenu.cpp:78
namespace f4m_142a85ea0 {
// src: PC_PDB_2019 0x142a85ea0: sCClubTabRightSoundFile. One definition, two functions: its dynamic initializer 0x142a85ea0 and its atexit
// destructor 0x142bcd750.
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
}   // namespace f4m_142a85ea0

// @f4 0x142a85ef0
// `dynamic initializer for 'sCreationsDownloadDirectory''   creationclubmenu.cpp:69
namespace f4m_142a85f00 {
// src: PC_PDB_2019 0x142a85f00: sCreationsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a85f00 and its atexit
// destructor 0x142bcd790.
SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
}   // namespace f4m_142a85f00

// @f4 0x142a85f50
// `dynamic initializer for 'sCreationsInstallDirectory''   creationclubmenu.cpp:70
namespace f4m_142a85f60 {
// src: PC_PDB_2019 0x142a85f60: sCreationsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a85f60 and its atexit
// destructor 0x142bcd7d0.
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142a85f60

// @f4 0x142bcd540
// `dynamic atexit destructor for 'fSteamPollDuration''
namespace f4m_142bcd550 {
// src: PC_PDB_2019 0x142a85b40: fSteamPollDuration. One definition, two functions: its dynamic initializer 0x142a85b40 and its atexit
// destructor 0x142bcd550.
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);
}   // namespace f4m_142bcd550

// @f4 0x142bcd580
// `dynamic atexit destructor for 'fSteamPollInterval''
namespace f4m_142bcd590 {
// src: PC_PDB_2019 0x142a85bb0: fSteamPollInterval. One definition, two functions: its dynamic initializer 0x142a85bb0 and its atexit
// destructor 0x142bcd590.
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
}   // namespace f4m_142bcd590

// @f4 0x142bcd5c0
// `dynamic atexit destructor for 'sCClubCancelSoundFile''
namespace f4m_142bcd5d0 {
// src: PC_PDB_2019 0x142a85c60: sCClubCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a85c60 and its atexit
// destructor 0x142bcd5d0.
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
}   // namespace f4m_142bcd5d0

// @f4 0x142bcd600
// `dynamic atexit destructor for 'sCClubFocusSoundFile''
namespace f4m_142bcd610 {
// src: PC_PDB_2019 0x142a85cc0: sCClubFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a85cc0 and its atexit
// destructor 0x142bcd610.
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
}   // namespace f4m_142bcd610

// @f4 0x142bcd640
// `dynamic atexit destructor for 'sCClubOKSoundFile''
namespace f4m_142bcd650 {
// src: PC_PDB_2019 0x142a85d20: sCClubOKSoundFile. One definition, two functions: its dynamic initializer 0x142a85d20 and its atexit
// destructor 0x142bcd650.
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
}   // namespace f4m_142bcd650

// @f4 0x142bcd680
// `dynamic atexit destructor for 'sCClubPopupSoundFile''
namespace f4m_142bcd690 {
// src: PC_PDB_2019 0x142a85d80: sCClubPopupSoundFile. One definition, two functions: its dynamic initializer 0x142a85d80 and its atexit
// destructor 0x142bcd690.
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
}   // namespace f4m_142bcd690

// @f4 0x142bcd6c0
// `dynamic atexit destructor for 'sCClubPurchaseSoundFile''
namespace f4m_142bcd6d0 {
// src: PC_PDB_2019 0x142a85de0: sCClubPurchaseSoundFile. One definition, two functions: its dynamic initializer 0x142a85de0 and its atexit
// destructor 0x142bcd6d0.
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
}   // namespace f4m_142bcd6d0

// @f4 0x142bcd700
// `dynamic atexit destructor for 'sCClubTabLeftSoundFile''
namespace f4m_142bcd710 {
// src: PC_PDB_2019 0x142a85e40: sCClubTabLeftSoundFile. One definition, two functions: its dynamic initializer 0x142a85e40 and its atexit
// destructor 0x142bcd710.
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
}   // namespace f4m_142bcd710

// @f4 0x142bcd740
// `dynamic atexit destructor for 'sCClubTabRightSoundFile''
namespace f4m_142bcd750 {
// src: PC_PDB_2019 0x142a85ea0: sCClubTabRightSoundFile. One definition, two functions: its dynamic initializer 0x142a85ea0 and its atexit
// destructor 0x142bcd750.
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
}   // namespace f4m_142bcd750

// @f4 0x142bcd780
// `dynamic atexit destructor for 'sCreationsDownloadDirectory''
namespace f4m_142bcd790 {
// src: PC_PDB_2019 0x142a85f00: sCreationsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a85f00 and its atexit
// destructor 0x142bcd790.
SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
}   // namespace f4m_142bcd790

// @f4 0x142bcd7c0
// `dynamic atexit destructor for 'sCreationsInstallDirectory''
namespace f4m_142bcd7d0 {
// src: PC_PDB_2019 0x142a85f60: sCreationsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a85f60 and its atexit
// destructor 0x142bcd7d0.
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142bcd7d0
