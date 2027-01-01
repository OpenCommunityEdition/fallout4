#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b15590
// `dynamic initializer for 'fDebugFontSize''   bsscaleformmanager.cpp:42
namespace f4m_142b155a0 {
// src: PC_PDB_2019 0x142b155a0: fDebugFontSize. One definition, two functions: its dynamic initializer 0x142b155a0 and its atexit
// destructor 0x142c01260.
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
}   // namespace f4m_142b155a0

// @f4 0x142b15600
// `anonymous namespace'::`dynamic initializer for 'fSafeZoneX''   bsscaleformmanager.cpp:61
namespace f4m_142b15610 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSafeZoneX();
extern "C" uint8_t DAT_143866bd8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15610() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143866bd8);
    etMemContextS = prev;
    atexit_f(destroy_fSafeZoneX);
}
}   // namespace f4m_142b15610

// @f4 0x142b15670
// `anonymous namespace'::`dynamic initializer for 'fSafeZoneXWide16x10''   bsscaleformmanager.cpp:65
namespace f4m_142b15680 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSafeZoneXWide16x10();
extern "C" uint8_t DAT_143866c38[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15680() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143866c38);
    etMemContextS = prev;
    atexit_f(destroy_fSafeZoneXWide16x10);
}
}   // namespace f4m_142b15680

// @f4 0x142b156e0
// `anonymous namespace'::`dynamic initializer for 'fSafeZoneXWide''   bsscaleformmanager.cpp:63
namespace f4m_142b156f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSafeZoneXWide();
extern "C" uint8_t DAT_143866c08[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b156f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143866c08);
    etMemContextS = prev;
    atexit_f(destroy_fSafeZoneXWide);
}
}   // namespace f4m_142b156f0

// @f4 0x142b15750
// `anonymous namespace'::`dynamic initializer for 'fSafeZoneY''   bsscaleformmanager.cpp:62
namespace f4m_142b15760 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSafeZoneY();
extern "C" uint8_t DAT_143866bf0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15760() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143866bf0);
    etMemContextS = prev;
    atexit_f(destroy_fSafeZoneY);
}
}   // namespace f4m_142b15760

// @f4 0x142b157c0
// `anonymous namespace'::`dynamic initializer for 'fSafeZoneYWide16x10''   bsscaleformmanager.cpp:66
namespace f4m_142b157d0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSafeZoneYWide16x10();
extern "C" uint8_t DAT_143866c50[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b157d0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143866c50);
    etMemContextS = prev;
    atexit_f(destroy_fSafeZoneYWide16x10);
}
}   // namespace f4m_142b157d0

// @f4 0x142b15830
// `anonymous namespace'::`dynamic initializer for 'fSafeZoneYWide''   bsscaleformmanager.cpp:64
namespace f4m_142b15840 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSafeZoneYWide();
extern "C" uint8_t DAT_143866c20[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15840() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143866c20);
    etMemContextS = prev;
    atexit_f(destroy_fSafeZoneYWide);
}
}   // namespace f4m_142b15840
