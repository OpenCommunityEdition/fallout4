#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa3b30
// `dynamic initializer for 'iNumBitsForFullySeen''   seendata.cpp:36
namespace f4m_142aa3b40 {
// src: PC_PDB_2019 0x142aa3b40: iNumBitsForFullySeen. One definition, two functions: its dynamic initializer 0x142aa3b40 and its atexit
// destructor 0x142bdc620.
SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);
}   // namespace f4m_142aa3b40

// @f4 0x142bdc610
// `dynamic atexit destructor for 'iNumBitsForFullySeen''
namespace f4m_142bdc620 {
// src: PC_PDB_2019 0x142aa3b40: iNumBitsForFullySeen. One definition, two functions: its dynamic initializer 0x142aa3b40 and its atexit
// destructor 0x142bdc620.
SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);
}   // namespace f4m_142bdc620
