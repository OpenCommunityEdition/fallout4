#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4a500
// `dynamic initializer for 'BSFadeNode::fLODMultTrees''   bsfadenode.cpp:117
namespace f4m_142b4a510 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fLODMultTrees();
extern "C" uint8_t BSFadeNode_fLODMultTrees[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b4a510() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSFadeNode_fLODMultTrees);
    etMemContextS = prev;
    atexit_f(destroy_fLODMultTrees);
}
}   // namespace f4m_142b4a510
