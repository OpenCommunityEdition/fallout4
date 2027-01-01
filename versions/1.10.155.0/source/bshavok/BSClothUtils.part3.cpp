#include "f4_common.h"


// @f4 0x142af81f0
// BSClothUtils::`dynamic initializer for 'fMaxBoneSpeedBeforeDefaultStiffness''   bsclothutils.cpp:1096
namespace f4m_142af8200 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSClothUtils_destroy_fMaxBoneSpeedBeforeDefaultStiffness();
extern "C" uint8_t BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af8200() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness);
    etMemContextS = prev;
    atexit_f(BSClothUtils_destroy_fMaxBoneSpeedBeforeDefaultStiffness);
}
}   // namespace f4m_142af8200

// @f4 0x142af8260
// BSClothUtils::`dynamic initializer for 'fMaxRootAngleBeforeTeleport''   bsclothutils.cpp:1093
namespace f4m_142af8270 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSClothUtils_destroy_fMaxRootAngleBeforeTeleport();
extern "C" uint8_t BSClothUtils_fMaxRootAngleBeforeTeleport[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af8270() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSClothUtils_fMaxRootAngleBeforeTeleport);
    etMemContextS = prev;
    atexit_f(BSClothUtils_destroy_fMaxRootAngleBeforeTeleport);
}
}   // namespace f4m_142af8270

// @f4 0x142af82d0
// BSClothUtils::`dynamic initializer for 'fMaxRootDistanceBeforeTeleport''   bsclothutils.cpp:1090
namespace f4m_142af82e0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSClothUtils_destroy_fMaxRootDistanceBeforeTeleport();
extern "C" uint8_t BSClothUtils_fMaxRootDistanceBeforeTeleport[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af82e0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSClothUtils_fMaxRootDistanceBeforeTeleport);
    etMemContextS = prev;
    atexit_f(BSClothUtils_destroy_fMaxRootDistanceBeforeTeleport);
}
}   // namespace f4m_142af82e0
