#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bd610
// `dynamic initializer for 'bNVFlexDrawDebris''   debrisrenderer.cpp:26
namespace f4m_1429bd620 {
// src: PC_PDB_2019 0x1429bd620: bNVFlexDrawDebris. One definition, two functions: its dynamic initializer 0x1429bd620 and its atexit
// destructor 0x142b60d30.
SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);
}   // namespace f4m_1429bd620

// @f4 0x1429bd670
// `dynamic initializer for 'bNVFlexInstanceDebris''   debrisrenderer.cpp:27
namespace f4m_1429bd680 {
// src: PC_PDB_2019 0x1429bd680: bNVFlexInstanceDebris. One definition, two functions: its dynamic initializer 0x1429bd680 and its atexit
// destructor 0x142b60d70.
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);
}   // namespace f4m_1429bd680

// @f4 0x142b60d20
// `dynamic atexit destructor for 'bNVFlexDrawDebris''
namespace f4m_142b60d30 {
// src: PC_PDB_2019 0x1429bd620: bNVFlexDrawDebris. One definition, two functions: its dynamic initializer 0x1429bd620 and its atexit
// destructor 0x142b60d30.
SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);
}   // namespace f4m_142b60d30

// @f4 0x142b60d60
// `dynamic atexit destructor for 'bNVFlexInstanceDebris''
namespace f4m_142b60d70 {
// src: PC_PDB_2019 0x1429bd680: bNVFlexInstanceDebris. One definition, two functions: its dynamic initializer 0x1429bd680 and its atexit
// destructor 0x142b60d70.
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);
}   // namespace f4m_142b60d70
