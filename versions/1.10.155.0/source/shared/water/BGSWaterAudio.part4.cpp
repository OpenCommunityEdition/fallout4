#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a68030
// `anonymous namespace'::`dynamic initializer for 'fWaterAudioFadeOutSeconds''   bgswateraudio.cpp:42
namespace f4m_142a68040 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWaterAudioFadeOutSeconds();
extern "C" uint8_t DAT_143749f68[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a68040() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143749f68);
    etMemContextS = prev;
    atexit_f(destroy_fWaterAudioFadeOutSeconds);
}
}   // namespace f4m_142a68040
