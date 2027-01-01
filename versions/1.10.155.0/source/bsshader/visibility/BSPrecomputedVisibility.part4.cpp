#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b499e0
// BSPrecomputedVisibility::`dynamic initializer for 'fAccurateOcclusionThresholdDefault''   bsprecomputedvisibility.cpp:282
namespace f4m_142b499f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSPrecomputedVisibility_destroy_fAccurateOcclusionThresholdDefault();
extern "C" uint8_t BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b499f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault);
    etMemContextS = prev;
    atexit_f(BSPrecomputedVisibility_destroy_fAccurateOcclusionThresholdDefault);
}
}   // namespace f4m_142b499f0

// @f4 0x142b49a50
// BSPrecomputedVisibility::`dynamic initializer for 'fPreVisCameraBufferNear''   bsprecomputedvisibility.cpp:266
namespace f4m_142b49a60 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSPrecomputedVisibility_destroy_fPreVisCameraBufferNear();
extern "C" uint8_t BSPrecomputedVisibility_fPreVisCameraBufferNear[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b49a60() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSPrecomputedVisibility_fPreVisCameraBufferNear);
    etMemContextS = prev;
    atexit_f(BSPrecomputedVisibility_destroy_fPreVisCameraBufferNear);
}
}   // namespace f4m_142b49a60

// @f4 0x142b49ac0
// BSPrecomputedVisibility::`dynamic initializer for 'fPreVisCameraZShift''   bsprecomputedvisibility.cpp:267
namespace f4m_142b49ad0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSPrecomputedVisibility_destroy_fPreVisCameraZShift();
extern "C" uint8_t BSPrecomputedVisibility_fPreVisCameraZShift[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b49ad0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSPrecomputedVisibility_fPreVisCameraZShift);
    etMemContextS = prev;
    atexit_f(BSPrecomputedVisibility_destroy_fPreVisCameraZShift);
}
}   // namespace f4m_142b49ad0
