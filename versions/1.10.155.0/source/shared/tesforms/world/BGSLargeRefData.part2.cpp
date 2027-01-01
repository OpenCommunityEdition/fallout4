#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cac00
// `dynamic initializer for 'fLargeRefMinSize''   bgslargerefdata.cpp:34
namespace f4m_1429cac10 {
// src: PC_PDB_2019 0x1429cac10: fLargeRefMinSize. One definition, two functions: its dynamic initializer 0x1429cac10 and its atexit
// destructor 0x142b68110.
SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);
}   // namespace f4m_1429cac10

// @f4 0x142b68100
// `dynamic atexit destructor for 'fLargeRefMinSize''
namespace f4m_142b68110 {
// src: PC_PDB_2019 0x1429cac10: fLargeRefMinSize. One definition, two functions: its dynamic initializer 0x1429cac10 and its atexit
// destructor 0x142b68110.
SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);
}   // namespace f4m_142b68110
