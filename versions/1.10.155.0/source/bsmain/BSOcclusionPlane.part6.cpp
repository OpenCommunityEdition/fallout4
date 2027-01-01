#include "f4_common.h"


// @f4 0x142af4b50
// `anonymous namespace'::`dynamic initializer for 'fPortalFadeMultiplier''   bsocclusionplane.cpp:31
namespace f4m_142af4b60 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPortalFadeMultiplier();
extern "C" uint8_t DAT_14384e6e0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af4b60() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14384e6e0);
    etMemContextS = prev;
    atexit_f(destroy_fPortalFadeMultiplier);
}
}   // namespace f4m_142af4b60
