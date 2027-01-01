#include "f4_common.h"


// @f4 0x142ae0f30
// `anonymous namespace'::`dynamic initializer for 'fMaxSpeedAdjustmentPercentS''   animationspeedinformationconcreteclasses.cpp:24
namespace f4m_142ae0f40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxSpeedAdjustmentPercentS();
extern "C" uint8_t DAT_14382cd10[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0f40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14382cd10);
    etMemContextS = prev;
    atexit_f(destroy_fMaxSpeedAdjustmentPercentS);
}
}   // namespace f4m_142ae0f40
