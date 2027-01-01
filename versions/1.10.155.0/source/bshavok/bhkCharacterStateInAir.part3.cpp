#include "f4_common.h"


// @f4 0x142b14700
// `anonymous namespace'::`dynamic initializer for 'fInAirFallingCharGravityMult''   bhkcharacterstateinair.cpp:24
namespace f4m_142b14710 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fInAirFallingCharGravityMult();
extern "C" uint8_t DAT_143863688[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b14710() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143863688);
    etMemContextS = prev;
    atexit_f(destroy_fInAirFallingCharGravityMult);
}
}   // namespace f4m_142b14710
