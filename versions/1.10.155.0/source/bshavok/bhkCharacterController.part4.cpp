#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af7b90
// `dynamic initializer for 'bhkCharacterController::fCharControllerWarpDistSqr''   bhkcharactercontroller.cpp:510
namespace f4m_142af7ba0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fCharControllerWarpDistSqr();
extern "C" uint8_t bhkCharacterController_fCharControllerWarpDistSqr[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7ba0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &bhkCharacterController_fCharControllerWarpDistSqr);
    etMemContextS = prev;
    atexit_f(destroy_fCharControllerWarpDistSqr);
}
}   // namespace f4m_142af7ba0

// @f4 0x142af7cc0
// `anonymous namespace'::`dynamic initializer for 'fGoodPosCastCheckDepthS''   bhkcharactercontroller.cpp:3183
namespace f4m_142af7cd0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fGoodPosCastCheckDepthS();
extern "C" uint8_t DAT_143853330[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7cd0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143853330);
    etMemContextS = prev;
    atexit_f(destroy_fGoodPosCastCheckDepthS);
}
}   // namespace f4m_142af7cd0

// @f4 0x142af7d30
// `anonymous namespace'::`dynamic initializer for 'fGoodPosCheckDepthS''   bhkcharactercontroller.cpp:3182
namespace f4m_142af7d40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fGoodPosCheckDepthS();
extern "C" uint8_t DAT_143853318[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7d40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143853318);
    etMemContextS = prev;
    atexit_f(destroy_fGoodPosCheckDepthS);
}
}   // namespace f4m_142af7d40

// @f4 0x142af7da0
// `anonymous namespace'::`dynamic initializer for 'fStepHeightModifier''   bhkcharactercontroller.cpp:3437
namespace f4m_142af7db0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fStepHeightModifier();
extern "C" uint8_t DAT_143853348[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7db0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143853348);
    etMemContextS = prev;
    atexit_f(destroy_fStepHeightModifier);
}
}   // namespace f4m_142af7db0
