#include "f4_common.h"


// @f4 0x142aa48e0
// `anonymous namespace'::`dynamic initializer for 'fTextureUpgradeDisabledMinSpeed''   texturemanager.cpp:70
namespace f4m_142aa48f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fTextureUpgradeDisabledMinSpeed();
extern "C" uint8_t DAT_143791ea0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa48f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143791ea0);
    etMemContextS = prev;
    atexit_f(destroy_fTextureUpgradeDisabledMinSpeed);
}
}   // namespace f4m_142aa48f0

// @f4 0x142aa4950
// `anonymous namespace'::`dynamic initializer for 'fUpdateTextureTime''   texturemanager.cpp:60
namespace f4m_142aa4960 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fUpdateTextureTime();
extern "C" uint8_t DAT_143791e10[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa4960() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143791e10);
    etMemContextS = prev;
    atexit_f(destroy_fUpdateTextureTime);
}
}   // namespace f4m_142aa4960
