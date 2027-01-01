#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6c770
// `dynamic initializer for 'fMaxTimeToMarkSecS''   bgssynchronizedanimationmanager.cpp:303
namespace f4m_142a6c780 {
// src: PC_PDB_2019 0x142a6c780: fMaxTimeToMarkSecS. One definition, two functions: its dynamic initializer 0x142a6c780 and its atexit
// destructor 0x142bc2a00.
SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
}   // namespace f4m_142a6c780
