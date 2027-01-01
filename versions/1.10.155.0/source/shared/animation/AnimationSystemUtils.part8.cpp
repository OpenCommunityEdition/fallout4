#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6c130
// `anonymous namespace'::`dynamic initializer for 'fMaxVelocityChangePercentS''   animationsystemutils.cpp:92
namespace f4m_142a6c140 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxVelocityChangePercentS();
extern "C" uint8_t DAT_14374b450[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6c140() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374b450);
    etMemContextS = prev;
    atexit_f(destroy_fMaxVelocityChangePercentS);
}
}   // namespace f4m_142a6c140
