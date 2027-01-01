#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c03190
// `dynamic atexit destructor for 'fTweeningMaxPercentSpeedDeltaSC''
namespace f4m_142c031a0 {
// src: PC_PDB_2019 0x142b3c640: fTweeningMaxPercentSpeedDeltaSC. One definition, two functions: its dynamic initializer 0x142b3c640 and its atexit
// destructor 0x142c031a0.
SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC("fTweeningMaxPercentSpeedDelta:Pathfinding", 0.2f);
}   // namespace f4m_142c031a0
