#include "f4_common.h"


// @f4 0x142af43e0
// `anonymous namespace'::`dynamic initializer for 'fBSTaskTime''   iomanager.cpp:729
namespace f4m_142af43f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBSTaskTime();
extern "C" uint8_t DAT_14384dd38[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af43f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14384dd38);
    etMemContextS = prev;
    atexit_f(destroy_fBSTaskTime);
}
}   // namespace f4m_142af43f0
