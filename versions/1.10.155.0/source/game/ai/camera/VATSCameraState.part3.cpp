#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac62b0
// `dynamic initializer for 'fCameraCasterMinTargetHeight_G''   vatscamerastate.cpp:23
namespace f4m_142ac62c0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fCameraCasterMinTargetHeight_G();
extern "C" uint8_t fCameraCasterMinTargetHeight_G_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac62c0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fCameraCasterMinTargetHeight_G_f);
    etMemContextS = prev;
    atexit_f(destroy_fCameraCasterMinTargetHeight_G);
}
}   // namespace f4m_142ac62c0

// @f4 0x142ac63a0
// `dynamic initializer for 'fVATSCameraCasterSpringStrength_G''   vatscamerastate.cpp:25
namespace f4m_142ac63b0 {
// src: PC_PDB_2019 0x142ac63b0: fVATSCameraCasterSpringStrength_G. One definition, two functions: its dynamic initializer 0x142ac63b0 and its atexit
// destructor 0x142bf0340.
SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G("fVATSCameraCasterSpringStrength", 10.0f);
}   // namespace f4m_142ac63b0
