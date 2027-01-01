#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab5c80
// `dynamic initializer for 'Projectile::fMostCommonRadius2S''   projectile.cpp:168
namespace f4m_142ab5c90 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMostCommonRadius2S();
extern "C" uint8_t Projectile_fMostCommonRadius2S[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab5c90() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &Projectile_fMostCommonRadius2S);
    etMemContextS = prev;
    atexit_f(destroy_fMostCommonRadius2S);
}
}   // namespace f4m_142ab5c90

// @f4 0x142ab5cf0
// `dynamic initializer for 'Projectile::fMostCommonRadius3S''   projectile.cpp:169
namespace f4m_142ab5d00 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMostCommonRadius3S();
extern "C" uint8_t Projectile_fMostCommonRadius3S[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab5d00() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &Projectile_fMostCommonRadius3S);
    etMemContextS = prev;
    atexit_f(destroy_fMostCommonRadius3S);
}
}   // namespace f4m_142ab5d00

// @f4 0x142ab5ff0
// `dynamic initializer for 'fProjectileDebugDuration''   projectile.cpp:121
namespace f4m_142ab6000 {
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
}   // namespace f4m_142ab6000

// @f4 0x142ab6060
// `dynamic initializer for 'fProjectileDefaultWaterSplashSize''   projectile.cpp:173
namespace f4m_142ab6070 {
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);
}   // namespace f4m_142ab6070

// @f4 0x142ab60d0
// `dynamic initializer for 'fProjectileMaxPenetration''   projectile.cpp:172
namespace f4m_142ab60e0 {
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
}   // namespace f4m_142ab60e0

// @f4 0x142ab6140
// `dynamic initializer for 'fProjectileNearMissDist''   projectile.cpp:171
namespace f4m_142ab6150 {
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
}   // namespace f4m_142ab6150
