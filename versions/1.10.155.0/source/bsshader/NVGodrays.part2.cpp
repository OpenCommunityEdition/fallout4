#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4ddd0
// `dynamic initializer for 'bNVGodraysEnable''   nvgodrays.cpp:45
namespace f4m_142b4dde0 {
// src: PC_PDB_2019 0x142b4dde0: bNVGodraysEnable. One definition, two functions: its dynamic initializer 0x142b4dde0 and its atexit
// destructor 0x142c0ab90.
SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);
}   // namespace f4m_142b4dde0

// @f4 0x142b4de30
// `dynamic initializer for 'iNVGodraysQuality''   nvgodrays.cpp:46
namespace f4m_142b4de40 {
// src: PC_PDB_2019 0x142b4de40: iNVGodraysQuality. One definition, two functions: its dynamic initializer 0x142b4de40 and its atexit
// destructor 0x142c0abd0.
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);
}   // namespace f4m_142b4de40

// @f4 0x142c0ab80
// `dynamic atexit destructor for 'bNVGodraysEnable''
namespace f4m_142c0ab90 {
// src: PC_PDB_2019 0x142b4dde0: bNVGodraysEnable. One definition, two functions: its dynamic initializer 0x142b4dde0 and its atexit
// destructor 0x142c0ab90.
SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);
}   // namespace f4m_142c0ab90

// @f4 0x142c0abc0
// `dynamic atexit destructor for 'iNVGodraysQuality''
namespace f4m_142c0abd0 {
// src: PC_PDB_2019 0x142b4de40: iNVGodraysQuality. One definition, two functions: its dynamic initializer 0x142b4de40 and its atexit
// destructor 0x142c0abd0.
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);
}   // namespace f4m_142c0abd0
