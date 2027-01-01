#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6e8b0
// `dynamic initializer for 'fDistanceModForInteriorCompanionWarping''   bgsprocedurecompanionutils.cpp:72
namespace f4m_142a6e8c0 {
// src: PC_PDB_2019 0x142a6e8c0: fDistanceModForInteriorCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e8c0 and its atexit
// destructor 0x142bc38c0.
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
}   // namespace f4m_142a6e8c0

// @f4 0x142a6e940
// `dynamic initializer for 'fMaxPathDistanceForCompanionWarping''   bgsprocedurecompanionutils.cpp:70
namespace f4m_142a6e950 {
// src: PC_PDB_2019 0x142a6e950: fMaxPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e950 and its atexit
// destructor 0x142bc3900.
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);
}   // namespace f4m_142a6e950

// @f4 0x142a6e9b0
// `dynamic initializer for 'fMinPathDistanceForCompanionWarping''   bgsprocedurecompanionutils.cpp:69
namespace f4m_142a6e9c0 {
// src: PC_PDB_2019 0x142a6e9c0: fMinPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e9c0 and its atexit
// destructor 0x142bc3940.
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
}   // namespace f4m_142a6e9c0

// @f4 0x142a6ea20
// `dynamic initializer for 'fPercentOfPathToJumpForCompanionWarping''   bgsprocedurecompanionutils.cpp:73
namespace f4m_142a6ea30 {
// src: PC_PDB_2019 0x142a6ea30: fPercentOfPathToJumpForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6ea30 and its atexit
// destructor 0x142bc3980.
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);
}   // namespace f4m_142a6ea30
