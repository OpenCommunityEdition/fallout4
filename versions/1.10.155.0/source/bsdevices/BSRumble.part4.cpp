#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aed180
// `anonymous namespace'::`dynamic initializer for 'fBigVibrationFactor''   bsrumble.cpp:73
namespace f4m_142aed190 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBigVibrationFactor();
extern "C" uint8_t DAT_143846308[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aed190() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143846308);
    etMemContextS = prev;
    atexit_f(destroy_fBigVibrationFactor);
}
}   // namespace f4m_142aed190

// @f4 0x142aed1f0
// `anonymous namespace'::`dynamic initializer for 'fSmallVibrationFactor''   bsrumble.cpp:72
namespace f4m_142aed200 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSmallVibrationFactor();
extern "C" uint8_t DAT_1438462f0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aed200() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438462f0);
    etMemContextS = prev;
    atexit_f(destroy_fSmallVibrationFactor);
}
}   // namespace f4m_142aed200
