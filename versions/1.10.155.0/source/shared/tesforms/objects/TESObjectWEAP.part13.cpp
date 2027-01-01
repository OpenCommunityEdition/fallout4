#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c69b0
// `dynamic initializer for 'f3PArrowTiltUpAngle''   tesobjectweap.cpp:128
namespace f4m_1429c69c0 {
struct SettingMgr_1429c69c0 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c69c0* SettingT_pCollection;
extern uint8_t f3PArrowTiltUpAngle_f;
void SettingT_InitCollection();
void destroy_f3PArrowTiltUpAngle();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_f3PArrowTiltUpAngle() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&f3PArrowTiltUpAngle_f);
    etMemContextS = prev;
    return atexit_f(destroy_f3PArrowTiltUpAngle);
}
}   // namespace f4m_1429c69c0

// @f4 0x1429c6c70
// `dynamic initializer for 'fCombatSneak2HSwordMult''   tesobjectweap.cpp:637
namespace f4m_1429c6c80 {
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
}   // namespace f4m_1429c6c80

// @f4 0x1429c6ce0
// `dynamic initializer for 'fCombatSneakBowMult''   tesobjectweap.cpp:639
namespace f4m_1429c6cf0 {
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
}   // namespace f4m_1429c6cf0

// @f4 0x1429c6fc0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapcAccuracyBonus''   tesobjectweapbridge.cxx:611
namespace f4m_1429c6fd0 {
struct SettingMgr_1429c6fd0 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c6fd0* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeapcAccuracyBonus;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeapcAccuracyBonus();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeapcAccuracyBonus() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeapcAccuracyBonus);
}
}   // namespace f4m_1429c6fd0

// @f4 0x1429c7180
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeStaggerValue''   tesobjectweapbridge.cxx:618
namespace f4m_1429c7190 {
struct SettingMgr_1429c7190 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c7190* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeapeStaggerValue;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeapeStaggerValue();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeapeStaggerValue() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeapeStaggerValue);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeapeStaggerValue);
}
}   // namespace f4m_1429c7190

// @f4 0x1429c7500
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelMinConeDegrees''   tesobjectweapbridge.cxx:573
namespace f4m_1429c7510 {
struct SettingMgr_1429c7510 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c7510* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeapfAimModelMinConeDegrees();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeapfAimModelMinConeDegrees() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_1429c7510

// @f4 0x1429c7b20
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfDamageToWeaponMult''   tesobjectweapbridge.cxx:540
namespace f4m_1429c7b30 {
struct SettingMgr_1429c7b30 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c7b30* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeapfDamageToWeaponMult;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeapfDamageToWeaponMult();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeapfDamageToWeaponMult() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeapfDamageToWeaponMult);
}
}   // namespace f4m_1429c7b30

// @f4 0x1429c7f80
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSecondaryDamage''   tesobjectweapbridge.cxx:542
namespace f4m_1429c7f90 {
struct SettingMgr_1429c7f90 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c7f90* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeapfSecondaryDamage;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeapfSecondaryDamage();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeapfSecondaryDamage() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeapfSecondaryDamage);
}
}   // namespace f4m_1429c7f90

// @f4 0x1429c8680
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappNPCAddAmmoList''   tesobjectweapbridge.cxx:605
namespace f4m_1429c8690 {
struct SettingMgr_1429c8690 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c8690* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeappNPCAddAmmoList;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeappNPCAddAmmoList();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeappNPCAddAmmoList() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeappNPCAddAmmoList);
}
}   // namespace f4m_1429c8690

// @f4 0x1429c8840
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapuiValue''   tesobjectweapbridge.cxx:570
namespace f4m_1429c8850 {
struct SettingMgr_1429c8850 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429c8850* SettingT_pCollection_2;
extern uint8_t WeaponProperties_fPropModScaleWeapuiValue;
void SettingT_InitCollection_2();
void WeaponProperties_destroy_fPropModScaleWeapuiValue();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int WeaponProperties_init_fPropModScaleWeapuiValue() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&WeaponProperties_fPropModScaleWeapuiValue);
    etMemContextS = prev;
    return atexit_f(WeaponProperties_destroy_fPropModScaleWeapuiValue);
}
}   // namespace f4m_1429c8850
