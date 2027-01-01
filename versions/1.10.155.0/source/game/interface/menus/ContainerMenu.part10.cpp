#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac7980
// `dynamic initializer for 'fPackratRatio''   containermenu.cpp:56
namespace f4m_142ac7990 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPackratRatio();
extern "C" uint8_t fPackratRatio_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac7990() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fPackratRatio_f);
    etMemContextS = prev;
    atexit_f(destroy_fPackratRatio);
}
}   // namespace f4m_142ac7990
