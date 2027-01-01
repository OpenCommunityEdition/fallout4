#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84250
// `dynamic initializer for 'fExplosiveIndicatorScreenRadius''   hudflashobjects.cpp:21
namespace f4m_142a84260 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fExplosiveIndicatorScreenRadius();
extern "C" uint8_t fExplosiveIndicatorScreenRadius_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a84260() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fExplosiveIndicatorScreenRadius_f);
    etMemContextS = prev;
    atexit_f(destroy_fExplosiveIndicatorScreenRadius);
}
}   // namespace f4m_142a84260
