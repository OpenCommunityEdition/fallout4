#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d9620
// `dynamic initializer for 'fHitCasterSizeLarge''   hitcaster.cpp:34
namespace f4m_1429d9630 {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace f4m_1429d9630

// @f4 0x1429d9690
// `dynamic initializer for 'fHitCasterSizeSmall''   hitcaster.cpp:33
namespace f4m_1429d96a0 {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace f4m_1429d96a0

// @f4 0x142b70360
// `dynamic atexit destructor for 'fHitCasterSizeLarge''
namespace f4m_142b70370 {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace f4m_142b70370

// @f4 0x142b703a0
// `dynamic atexit destructor for 'fHitCasterSizeSmall''
namespace f4m_142b703b0 {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace f4m_142b703b0
