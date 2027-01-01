#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b3a6e0
// `dynamic initializer for 'bWarnIfHighLevelSearchFailsS''   bsnavmeshinfosearch.cpp:33
namespace f4m_142b3a6f0 {
// src: PC_PDB_2019 0x142b3a6f0: bWarnIfHighLevelSearchFailsS. One definition, two functions: its dynamic initializer 0x142b3a6f0 and its atexit
// destructor 0x142c026c0.
SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
}   // namespace f4m_142b3a6f0

// @f4 0x142c026b0
// `dynamic atexit destructor for 'bWarnIfHighLevelSearchFailsS''
namespace f4m_142c026c0 {
// src: PC_PDB_2019 0x142b3a6f0: bWarnIfHighLevelSearchFailsS. One definition, two functions: its dynamic initializer 0x142b3a6f0 and its atexit
// destructor 0x142c026c0.
SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
}   // namespace f4m_142c026c0

// @f4 0x142c026f0
// `dynamic atexit destructor for 'fMinimalUsePathingCostSC''
namespace f4m_142c02700 {
// src: PC_PDB_2019 0x142b3a770: fMinimalUsePathingCostSC. One definition, two functions: its dynamic initializer 0x142b3a770 and its atexit
// destructor 0x142c02700.
SettingT<INISettingCollection> fMinimalUsePathingCostSC("fMinimalUsePathingCost:Pathfinding", 409600.0f);
}   // namespace f4m_142c02700
