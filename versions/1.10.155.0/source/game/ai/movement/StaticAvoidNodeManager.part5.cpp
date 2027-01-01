#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab16d0
// `anonymous namespace'::`dynamic initializer for 'fNodeDistanceThresholdSC''   staticavoidnodemanager.cpp:34
namespace f4m_142ab16e0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fNodeDistanceThresholdSC();
extern "C" uint8_t DAT_14379ae68[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab16e0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379ae68);
    etMemContextS = prev;
    atexit_f(destroy_fNodeDistanceThresholdSC);
}
}   // namespace f4m_142ab16e0
