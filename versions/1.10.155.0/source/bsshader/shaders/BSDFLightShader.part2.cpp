#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b4fa80
// `dynamic initializer for 'uiOrthoShadowFilter''   bsdflightshader.cpp:43
namespace f4m_142b4fa90 {
// src: PC_PDB_2019 0x142b4fa90: uiOrthoShadowFilter. One definition, two functions: its dynamic initializer 0x142b4fa90 and its atexit
// destructor 0x142c0b7d0.
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);
}   // namespace f4m_142b4fa90

// @f4 0x142b4fae0
// `dynamic initializer for 'uiShadowFilter''   bsdflightshader.cpp:42
namespace f4m_142b4faf0 {
// src: PC_PDB_2019 0x142b4faf0: uiShadowFilter. One definition, two functions: its dynamic initializer 0x142b4faf0 and its atexit
// destructor 0x142c0b810.
SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
}   // namespace f4m_142b4faf0

// @f4 0x142c0b7c0
// `dynamic atexit destructor for 'uiOrthoShadowFilter''
namespace f4m_142c0b7d0 {
// src: PC_PDB_2019 0x142b4fa90: uiOrthoShadowFilter. One definition, two functions: its dynamic initializer 0x142b4fa90 and its atexit
// destructor 0x142c0b7d0.
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);
}   // namespace f4m_142c0b7d0

// @f4 0x142c0b800
// `dynamic atexit destructor for 'uiShadowFilter''
namespace f4m_142c0b810 {
// src: PC_PDB_2019 0x142b4faf0: uiShadowFilter. One definition, two functions: its dynamic initializer 0x142b4faf0 and its atexit
// destructor 0x142c0b810.
SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
}   // namespace f4m_142c0b810
