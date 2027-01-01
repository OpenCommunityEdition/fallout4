#include "f4_common.h"


// @f4 0x142b14870
// `anonymous namespace'::`dynamic initializer for 'fUnsupportCastLengthS''   bhkcharacterstateonground.cpp:39
namespace f4m_142b14880 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fUnsupportCastLengthS();
extern "C" uint8_t DAT_143863748[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b14880() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143863748);
    etMemContextS = prev;
    atexit_f(destroy_fUnsupportCastLengthS);
}
}   // namespace f4m_142b14880

// @f4 0x142b148e0
// `anonymous namespace'::`dynamic initializer for 'fUnsupportedGravMultS''   bhkcharacterstateonground.cpp:36
namespace f4m_142b148f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fUnsupportedGravMultS();
extern "C" uint8_t DAT_143863730[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b148f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143863730);
    etMemContextS = prev;
    atexit_f(destroy_fUnsupportedGravMultS);
}
}   // namespace f4m_142b148f0
