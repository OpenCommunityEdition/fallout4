#include "f4_common.h"


// @f4 0x142a6dc90
// `anonymous namespace'::`dynamic initializer for 'fAudioRumbleBigExponent''   bgsaudiomonitors.cpp:43
namespace f4m_142a6dca0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAudioRumbleBigExponent();
extern "C" uint8_t DAT_14374c9d0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dca0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374c9d0);
    etMemContextS = prev;
    atexit_f(destroy_fAudioRumbleBigExponent);
}
}   // namespace f4m_142a6dca0

// @f4 0x142a6dd00
// `anonymous namespace'::`dynamic initializer for 'fAudioRumbleSmallExponent''   bgsaudiomonitors.cpp:42
namespace f4m_142a6dd10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAudioRumbleSmallExponent();
extern "C" uint8_t DAT_14374c9b8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dd10() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374c9b8);
    etMemContextS = prev;
    atexit_f(destroy_fAudioRumbleSmallExponent);
}
}   // namespace f4m_142a6dd10

// @f4 0x142a6dd70
// `anonymous namespace'::`dynamic initializer for 'fBigRumbleDecayHalflife''   bgsaudiomonitors.cpp:47
namespace f4m_142a6dd80 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBigRumbleDecayHalflife();
extern "C" uint8_t DAT_14374ca30[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dd80() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374ca30);
    etMemContextS = prev;
    atexit_f(destroy_fBigRumbleDecayHalflife);
}
}   // namespace f4m_142a6dd80

// @f4 0x142a6dde0
// `anonymous namespace'::`dynamic initializer for 'fSidechainDecayHalflife''   bgsaudiomonitors.cpp:45
namespace f4m_142a6ddf0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSidechainDecayHalflife();
extern "C" uint8_t DAT_14374ca00[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6ddf0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374ca00);
    etMemContextS = prev;
    atexit_f(destroy_fSidechainDecayHalflife);
}
}   // namespace f4m_142a6ddf0

// @f4 0x142a6de50
// `anonymous namespace'::`dynamic initializer for 'fSmallRumbleDecayHalflife''   bgsaudiomonitors.cpp:46
namespace f4m_142a6de60 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSmallRumbleDecayHalflife();
extern "C" uint8_t DAT_14374ca18[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6de60() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374ca18);
    etMemContextS = prev;
    atexit_f(destroy_fSmallRumbleDecayHalflife);
}
}   // namespace f4m_142a6de60
