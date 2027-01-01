#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b4f960
// `dynamic initializer for 'bCompileOnRender''   bslightingshadercommon.cpp:27
namespace f4m_142b4f970 {
// src: PC_PDB_2019 0x142b4f970: bCompileOnRender. One definition, two functions: its dynamic initializer 0x142b4f970 and its atexit
// destructor 0x142c0b730.
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);
}   // namespace f4m_142b4f970

// @f4 0x142b4f9c0
// `dynamic initializer for 'bSimpleLightingMode''   bslightingshadercommon.cpp:26
namespace f4m_142b4f9d0 {
// src: PC_PDB_2019 0x142b4f9d0: bSimpleLightingMode. One definition, two functions: its dynamic initializer 0x142b4f9d0 and its atexit
// destructor 0x142c0b770.
SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
}   // namespace f4m_142b4f9d0

// @f4 0x142c0b720
// `dynamic atexit destructor for 'bCompileOnRender''
namespace f4m_142c0b730 {
// src: PC_PDB_2019 0x142b4f970: bCompileOnRender. One definition, two functions: its dynamic initializer 0x142b4f970 and its atexit
// destructor 0x142c0b730.
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);
}   // namespace f4m_142c0b730

// @f4 0x142c0b760
// `dynamic atexit destructor for 'bSimpleLightingMode''
namespace f4m_142c0b770 {
// src: PC_PDB_2019 0x142b4f9d0: bSimpleLightingMode. One definition, two functions: its dynamic initializer 0x142b4f9d0 and its atexit
// destructor 0x142c0b770.
SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
}   // namespace f4m_142c0b770
