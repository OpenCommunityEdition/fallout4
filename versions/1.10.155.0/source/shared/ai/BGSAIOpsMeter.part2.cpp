#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a55d70
// `dynamic initializer for 'iEnumRefsAllowedPerFrame''   bgsaiopsmeter.cpp:33
namespace f4m_142a55d80 {
// src: PC_PDB_2019 0x142a55d80: iEnumRefsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55d80 and its atexit
// destructor 0x142bb8290.
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);
}   // namespace f4m_142a55d80

// @f4 0x142a55dd0
// `dynamic initializer for 'iMaxPathRequestsPerFrameTracked''   bgsaiopsmeter.cpp:30
namespace f4m_142a55de0 {
// src: PC_PDB_2019 0x142a55de0: iMaxPathRequestsPerFrameTracked. One definition, two functions: its dynamic initializer 0x142a55de0 and its atexit
// destructor 0x142bb82d0.
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
}   // namespace f4m_142a55de0

// @f4 0x142a55e30
// `dynamic initializer for 'iPathRequestsAllowedPerFrame''   bgsaiopsmeter.cpp:26
namespace f4m_142a55e40 {
// src: PC_PDB_2019 0x142a55e40: iPathRequestsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55e40 and its atexit
// destructor 0x142bb8310.
SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
}   // namespace f4m_142a55e40

// @f4 0x142a55e90
// `dynamic initializer for 'iUpdateDetectionsAllowedPerFrame''   bgsaiopsmeter.cpp:37
namespace f4m_142a55ea0 {
// src: PC_PDB_2019 0x142a55ea0: iUpdateDetectionsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55ea0 and its atexit
// destructor 0x142bb8350.
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);
}   // namespace f4m_142a55ea0

// @f4 0x142bb8280
// `dynamic atexit destructor for 'iEnumRefsAllowedPerFrame''
namespace f4m_142bb8290 {
// src: PC_PDB_2019 0x142a55d80: iEnumRefsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55d80 and its atexit
// destructor 0x142bb8290.
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);
}   // namespace f4m_142bb8290

// @f4 0x142bb82c0
// `dynamic atexit destructor for 'iMaxPathRequestsPerFrameTracked''
namespace f4m_142bb82d0 {
// src: PC_PDB_2019 0x142a55de0: iMaxPathRequestsPerFrameTracked. One definition, two functions: its dynamic initializer 0x142a55de0 and its atexit
// destructor 0x142bb82d0.
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
}   // namespace f4m_142bb82d0

// @f4 0x142bb8300
// `dynamic atexit destructor for 'iPathRequestsAllowedPerFrame''
namespace f4m_142bb8310 {
// src: PC_PDB_2019 0x142a55e40: iPathRequestsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55e40 and its atexit
// destructor 0x142bb8310.
SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
}   // namespace f4m_142bb8310

// @f4 0x142bb8340
// `dynamic atexit destructor for 'iUpdateDetectionsAllowedPerFrame''
namespace f4m_142bb8350 {
// src: PC_PDB_2019 0x142a55ea0: iUpdateDetectionsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55ea0 and its atexit
// destructor 0x142bb8350.
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);
}   // namespace f4m_142bb8350
