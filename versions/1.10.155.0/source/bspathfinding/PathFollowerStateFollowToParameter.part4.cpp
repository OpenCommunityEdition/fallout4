#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40800
// `anonymous namespace'::`dynamic initializer for 'fDistFromPathForFollowingRadiusMultSC''   pathfollowerstatefollowtoparameter.cpp:39
namespace f4m_142b40810 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDistFromPathForFollowingRadiusMultSC();
extern "C" uint8_t DAT_1438ad660[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b40810() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438ad660);
    etMemContextS = prev;
    atexit_f(destroy_fDistFromPathForFollowingRadiusMultSC);
}
}   // namespace f4m_142b40810
