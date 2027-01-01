#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4edb0
// `dynamic initializer for 'iShadowMapResolution''   bsshaderrendertargets.cpp:30
namespace f4m_142b4edc0 {
// src: PC_PDB_2019 0x142b4edc0: iShadowMapResolution. One definition, two functions: its dynamic initializer 0x142b4edc0 and its atexit
// destructor 0x142c0b4b0.
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);
}   // namespace f4m_142b4edc0

// @f4 0x142b4ee10
// `dynamic initializer for 'uPipboyTargetHeight''   bsshaderrendertargets.cpp:29
namespace f4m_142b4ee20 {
// src: PC_PDB_2019 0x142b4ee20: uPipboyTargetHeight. One definition, two functions: its dynamic initializer 0x142b4ee20 and its atexit
// destructor 0x142c0b4f0.
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
}   // namespace f4m_142b4ee20

// @f4 0x142c0b4a0
// `dynamic atexit destructor for 'iShadowMapResolution''
namespace f4m_142c0b4b0 {
// src: PC_PDB_2019 0x142b4edc0: iShadowMapResolution. One definition, two functions: its dynamic initializer 0x142b4edc0 and its atexit
// destructor 0x142c0b4b0.
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);
}   // namespace f4m_142c0b4b0

// @f4 0x142c0b4e0
// `dynamic atexit destructor for 'uPipboyTargetHeight''
namespace f4m_142c0b4f0 {
// src: PC_PDB_2019 0x142b4ee20: uPipboyTargetHeight. One definition, two functions: its dynamic initializer 0x142b4ee20 and its atexit
// destructor 0x142c0b4f0.
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
}   // namespace f4m_142c0b4f0
