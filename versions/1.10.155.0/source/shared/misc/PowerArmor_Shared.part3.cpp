#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1429b2f00
// PowerArmor::`dynamic initializer for 'ArmorKeywordDO_SC''   powerarmor_shared.cpp:34
namespace f4m_1429b2f10 {
extern unsigned char PowerArmor_ArmorKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_ArmorKeywordDO_SC();

void PowerArmor_init_ArmorKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_ArmorKeywordDO_SC, "PowerArmorArmorKeyword_DO", 4, "Keyword found on armor made to be worn over the power armor frame");
    atexit_f(PowerArmor_destroy_ArmorKeywordDO_SC);
}
}   // namespace f4m_1429b2f10

// @f4 0x1429b2f40
// PowerArmor::`dynamic initializer for 'BatteryAutoLoadSoundDO_SC''   powerarmor_shared.cpp:50
namespace f4m_1429b2f50 {
extern unsigned char PowerArmor_BatteryAutoLoadSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryAutoLoadSoundDO_SC();

void PowerArmor_init_BatteryAutoLoadSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryAutoLoadSoundDO_SC, "PowerArmorBatteryAutoLoadSound_DO", 0x84, "Sound that plays when a fusion core is automatically inserted after one is completely drained while the user is in power armor");
    atexit_f(PowerArmor_destroy_BatteryAutoLoadSoundDO_SC);
}
}   // namespace f4m_1429b2f50

// @f4 0x1429b2f80
// PowerArmor::`dynamic initializer for 'BatteryCritcalSoundDO_SC''   powerarmor_shared.cpp:44
namespace f4m_1429b2f90 {
extern unsigned char PowerArmor_BatteryCritcalSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryCritcalSoundDO_SC();

void PowerArmor_init_BatteryCritcalSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryCritcalSoundDO_SC, "PowerArmorBatteryCriticalSound_DO", 0x84, "Sound played when the battery health becomes critically low");
    atexit_f(PowerArmor_destroy_BatteryCritcalSoundDO_SC);
}
}   // namespace f4m_1429b2f90

// @f4 0x1429b2fc0
// PowerArmor::`dynamic initializer for 'BatteryDamageRateValueDO_SC''   powerarmor_shared.cpp:58
namespace f4m_1429b2fd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t count, void* data);
int atexit_f(void* destructor);

extern unsigned char PowerArmor_BatteryDamageRateValueDO_SC[];
extern unsigned char DAT_142c60920[];
extern unsigned char PowerArmor_destroy_BatteryDamageRateValueDO_SC[];

void PowerArmor_init_BatteryDamageRateValueDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDamageRateValueDO_SC, "PowerArmorBatteryDamageRateValue_DO", 0x62, DAT_142c60920);
    atexit_f(PowerArmor_destroy_BatteryDamageRateValueDO_SC);
}
}   // namespace f4m_1429b2fd0

// @f4 0x1429b3000
// PowerArmor::`dynamic initializer for 'BatteryDepletedSoundDO_SC''   powerarmor_shared.cpp:48
namespace f4m_1429b3010 {
extern unsigned char PowerArmor_BatteryDepletedSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryDepletedSoundDO_SC();

void PowerArmor_init_BatteryDepletedSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDepletedSoundDO_SC, "PowerArmorBatteryLevelDepleted_DO", 0x84, "Sound played when the battery charge is completely depleted");
    atexit_f(PowerArmor_destroy_BatteryDepletedSoundDO_SC);
}
}   // namespace f4m_1429b3010

// @f4 0x1429b3040
// PowerArmor::`dynamic initializer for 'BatteryDrainSoundDO_SC''   powerarmor_shared.cpp:46
namespace f4m_1429b3050 {
extern unsigned char PowerArmor_BatteryDrainSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryDrainSoundDO_SC();

void PowerArmor_init_BatteryDrainSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDrainSoundDO_SC, "PowerArmorBatteryDrainSound_DO", 0x84, "Sound played when the battery charge begins to drain");
    atexit_f(PowerArmor_destroy_BatteryDrainSoundDO_SC);
}
}   // namespace f4m_1429b3050

// @f4 0x1429b3080
// PowerArmor::`dynamic initializer for 'BatteryKeywordDO_SC''   powerarmor_shared.cpp:31
namespace f4m_1429b3090 {
extern unsigned char PowerArmor_BatteryKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryKeywordDO_SC();

void PowerArmor_init_BatteryKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryKeywordDO_SC, "PowerArmorBatteryKeyword_DO", 4, "Keyword used to identify power armor battery misc objects");
    atexit_f(PowerArmor_destroy_BatteryKeywordDO_SC);
}
}   // namespace f4m_1429b3090

// @f4 0x1429b30c0
// PowerArmor::`dynamic initializer for 'BatteryMaximumSoundDO_SC''   powerarmor_shared.cpp:47
namespace f4m_1429b30d0 {
extern unsigned char PowerArmor_BatteryMaximumSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryMaximumSoundDO_SC();

void PowerArmor_init_BatteryMaximumSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryMaximumSoundDO_SC, "PowerArmorBatteryLevelMaximumSound_DO", 0x84, "Sound played when the battery charge reaches its maximum");
    atexit_f(PowerArmor_destroy_BatteryMaximumSoundDO_SC);
}
}   // namespace f4m_1429b30d0

// @f4 0x1429b3100
// PowerArmor::`dynamic initializer for 'BatteryRechargeSoundDO_SC''   powerarmor_shared.cpp:45
namespace f4m_1429b3110 {
extern unsigned char PowerArmor_BatteryRechargeSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryRechargeSoundDO_SC();

void PowerArmor_init_BatteryRechargeSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryRechargeSoundDO_SC, "PowerArmorBatteryRechargeSound_DO", 0x84, "Sound played when the battery charge begins to recharge");
    atexit_f(PowerArmor_destroy_BatteryRechargeSoundDO_SC);
}
}   // namespace f4m_1429b3110

// @f4 0x1429b3140
// PowerArmor::`dynamic initializer for 'CombatStyleDO_SC''   powerarmor_shared.cpp:63
namespace f4m_1429b3150 {
extern unsigned char PowerArmor_CombatStyleDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CombatStyleDO_SC();

void PowerArmor_init_CombatStyleDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CombatStyleDO_SC, "PowerArmorCombatStyle_DO", 0x53, "Combat style used by all actors while they are inside power armor");
    atexit_f(PowerArmor_destroy_CombatStyleDO_SC);
}
}   // namespace f4m_1429b3150

// @f4 0x1429b3180
// PowerArmor::`dynamic initializer for 'CoreEjectCountdownSoundDO_SC''   powerarmor_shared.cpp:41
namespace f4m_1429b3190 {
extern unsigned char PowerArmor_CoreEjectCountdownSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CoreEjectCountdownSoundDO_SC();

void PowerArmor_init_CoreEjectCountdownSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectCountdownSoundDO_SC, "PowerArmorCoreCountdownSound_DO", 0x84, "Sound played with each passing second of the core ejection sequence countdown");
    atexit_f(PowerArmor_destroy_CoreEjectCountdownSoundDO_SC);
}
}   // namespace f4m_1429b3190

// @f4 0x1429b31c0
// PowerArmor::`dynamic initializer for 'CoreEjectCountdownStartSoundDO_SC''   powerarmor_shared.cpp:40
namespace f4m_1429b31d0 {
extern unsigned char PowerArmor_CoreEjectCountdownStartSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CoreEjectCountdownStartSoundDO_SC();

void PowerArmor_init_CoreEjectCountdownStartSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectCountdownStartSoundDO_SC, "PowerArmorCoreEjectCountdownStartSound_DO", 0x84, "Sound played when battery health has reached zero and the core ejection sequence has started");
    atexit_f(PowerArmor_destroy_CoreEjectCountdownStartSoundDO_SC);
}
}   // namespace f4m_1429b31d0

// @f4 0x1429b3200
// PowerArmor::`dynamic initializer for 'CoreEjectSoundDO_SC''   powerarmor_shared.cpp:42
namespace f4m_1429b3210 {
extern unsigned char PowerArmor_CoreEjectSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CoreEjectSoundDO_SC();

void PowerArmor_init_CoreEjectSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectSoundDO_SC, "PowerArmorCoreEjectSound_DO", 0x84, "Sound played when fusion core is actually ejected");
    atexit_f(PowerArmor_destroy_CoreEjectSoundDO_SC);
}
}   // namespace f4m_1429b3210

// @f4 0x1429b3280
// PowerArmor::`dynamic initializer for 'DefaultBatteryObject_SC''   powerarmor_shared.cpp:65
namespace f4m_1429b3290 {
extern unsigned char PowerArmor_DefaultBatteryObject_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_DefaultBatteryObject_SC();

void PowerArmor_init_DefaultBatteryObject_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultBatteryObject_SC, "PowerArmorDefaultBatteryObject_DO", 0x2c, "Default power armor battery object");
    atexit_f(PowerArmor_destroy_DefaultBatteryObject_SC);
}
}   // namespace f4m_1429b3290

// @f4 0x1429b32c0
// PowerArmor::`dynamic initializer for 'DefaultFrameDO_SC''   powerarmor_shared.cpp:54
namespace f4m_1429b32d0 {
extern unsigned char PowerArmor_DefaultFrameDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_DefaultFrameDO_SC();

void PowerArmor_init_DefaultFrameDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultFrameDO_SC, "PowerArmorDefaultFrameArmor_DO", 0x1d, "Default power armor frame armor object");
    atexit_f(PowerArmor_destroy_DefaultFrameDO_SC);
}
}   // namespace f4m_1429b32d0

// @f4 0x1429b3300
// PowerArmor::`dynamic initializer for 'DefaultFrameFurnitureDO_SC''   powerarmor_shared.cpp:56
namespace f4m_1429b3310 {
extern unsigned char PowerArmor_DefaultFrameFurnitureDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_DefaultFrameFurnitureDO_SC();

void PowerArmor_init_DefaultFrameFurnitureDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultFrameFurnitureDO_SC, "PowerArmorDefaultFrameFurniture_DO", 0x2a, "default empty frame furniture");
    atexit_f(PowerArmor_destroy_DefaultFrameFurnitureDO_SC);
}
}   // namespace f4m_1429b3310

// @f4 0x1429b3350
// PowerArmor::`dynamic initializer for 'FrameKeywordDO_SC''   powerarmor_shared.cpp:35
namespace f4m_1429b3360 {
extern unsigned char PowerArmor_FrameKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FrameKeywordDO_SC();

void PowerArmor_init_FrameKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FrameKeywordDO_SC, "PowerArmorFrameKeyword_DO", 4, "Keyword necessary on base power armor frame armor objects");
    atexit_f(PowerArmor_destroy_FrameKeywordDO_SC);
}
}   // namespace f4m_1429b3360

// @f4 0x1429b3390
// PowerArmor::`dynamic initializer for 'FurnitureKeywordDO_SC''   powerarmor_shared.cpp:32
namespace f4m_1429b33a0 {
extern unsigned char PowerArmor_FurnitureKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FurnitureKeywordDO_SC();

void PowerArmor_init_FurnitureKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FurnitureKeywordDO_SC, "PowerArmorKeyword_DO", 4, "Keyword present on furniture that when activated causes a special race swap to occur on the activator");
    atexit_f(PowerArmor_destroy_FurnitureKeywordDO_SC);
}
}   // namespace f4m_1429b33a0

// @f4 0x1429b33d0
// PowerArmor::`dynamic initializer for 'FusionCoreLaunchPerkDO_SC''   powerarmor_shared.cpp:69
namespace f4m_1429b33e0 {
extern unsigned char PowerArmor_FusionCoreLaunchPerkDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FusionCoreLaunchPerkDO_SC();

void PowerArmor_init_FusionCoreLaunchPerkDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FusionCoreLaunchPerkDO_SC, "PowerArmorFusionCoreLaunchPerk_DO", 0x5f, "Perk that allows the player to fire the fusion core out the back of his power armor like a weapon");
    atexit_f(PowerArmor_destroy_FusionCoreLaunchPerkDO_SC);
}
}   // namespace f4m_1429b33e0

// @f4 0x1429b3410
// PowerArmor::`dynamic initializer for 'FusionCoreLaunchWeaponDO_SC''   powerarmor_shared.cpp:71
namespace f4m_1429b3420 {
extern unsigned char PowerArmor_FusionCoreLaunchWeaponDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FusionCoreLaunchWeaponDO_SC();

void PowerArmor_init_FusionCoreLaunchWeaponDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FusionCoreLaunchWeaponDO_SC, "PowerArmorFusionCoreLaunchWeapon_DO", 0x2b, "Weapon used to fire the fusion core out of the back of the power armor");
    atexit_f(PowerArmor_destroy_FusionCoreLaunchWeaponDO_SC);
}
}   // namespace f4m_1429b3420

// @f4 0x1429b3450
// PowerArmor::`dynamic initializer for 'InteriorHumSoundDO_SC''   powerarmor_shared.cpp:49
namespace f4m_1429b3460 {
extern unsigned char PowerArmor_InteriorHumSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_InteriorHumSoundDO_SC();

void PowerArmor_init_InteriorHumSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_InteriorHumSoundDO_SC, "PowerArmorInteriorHumSound_DO", 0x84, "Looping sound played while in 1st person in power armor");
    atexit_f(PowerArmor_destroy_InteriorHumSoundDO_SC);
}
}   // namespace f4m_1429b3460

// @f4 0x1429b3490
// PowerArmor::`dynamic initializer for 'InteriorSoundCategorySnapshot''   powerarmor_shared.cpp:67
namespace f4m_1429b34a0 {
extern unsigned char PowerArmor_InteriorSoundCategorySnapshot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_InteriorSoundCategorySnapshot();

void PowerArmor_init_InteriorSoundCategorySnapshot()
{
    BGSDefaultObject_ctor(PowerArmor_InteriorSoundCategorySnapshot, "PowerArmorInteriorSoundCategorySnapshot_DO", 0x98, "Sound category snapshot applied when in 1st person in power armor");
    atexit_f(PowerArmor_destroy_InteriorSoundCategorySnapshot);
}
}   // namespace f4m_1429b34a0

// @f4 0x1429b34d0
// PowerArmor::`dynamic initializer for 'PipboyLightOverrideDO_SC''   powerarmor_shared.cpp:61
namespace f4m_1429b34e0 {
extern unsigned char PowerArmor_PipboyLightOverrideDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PipboyLightOverrideDO_SC();

void PowerArmor_init_PipboyLightOverrideDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PipboyLightOverrideDO_SC, "PipboyLightOverride_DO", 0x22, "Light used instead of the pipboy light if the PipboyLightOverrideKeyword is present. Used for power armor helmet light");
    atexit_f(PowerArmor_destroy_PipboyLightOverrideDO_SC);
}
}   // namespace f4m_1429b34e0

// @f4 0x1429b3510
// PowerArmor::`dynamic initializer for 'PipboyLightOverrideKeywordDO_SC''   powerarmor_shared.cpp:33
namespace f4m_1429b3520 {
extern unsigned char PowerArmor_PipboyLightOverrideKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PipboyLightOverrideKeywordDO_SC();

void PowerArmor_init_PipboyLightOverrideKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PipboyLightOverrideKeywordDO_SC, "PipboyLightOverrideKeyword_DO", 4, "Keyword that if present on an actor specifies the actor uses the pipboy override light");
    atexit_f(PowerArmor_destroy_PipboyLightOverrideKeywordDO_SC);
}
}   // namespace f4m_1429b3520

// @f4 0x1429b3550
// PowerArmor::`dynamic initializer for 'PowerArmorLinkedFurnitureKeywordDO_SC''   powerarmor_shared.cpp:30
namespace f4m_1429b3560 {
extern unsigned char PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PowerArmorLinkedFurnitureKeywordDO_SC();

void PowerArmor_init_PowerArmorLinkedFurnitureKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC, "PowerArmorLinkedFurnitureKeyword_DO", 4, "Keyword that marks the link from an actor to the power armor furniture they are using or will use");
    atexit_f(PowerArmor_destroy_PowerArmorLinkedFurnitureKeywordDO_SC);
}
}   // namespace f4m_1429b3560

// @f4 0x1429b3590
// PowerArmor::`dynamic initializer for 'PowerArmorRaceDO_SC''   powerarmor_shared.cpp:52
namespace f4m_1429b35a0 {
extern unsigned char PowerArmor_PowerArmorRaceDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PowerArmorRaceDO_SC();

void PowerArmor_init_PowerArmorRaceDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerArmorRaceDO_SC, "PowerArmorRace_DO", 0x11, "Race used for visuals for actors when they are in power armor");
    atexit_f(PowerArmor_destroy_PowerArmorRaceDO_SC);
}
}   // namespace f4m_1429b35a0

// @f4 0x1429b35d0
// PowerArmor::`dynamic initializer for 'PowerDownSoundDO_SC''   powerarmor_shared.cpp:43
namespace f4m_1429b35e0 {
extern unsigned char PowerArmor_PowerDownSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PowerDownSoundDO_SC();

void PowerArmor_init_PowerDownSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerDownSoundDO_SC, "PowerArmorPowerDownSound_DO", 0x84, "Sound played after the core has ejected as the armor begins to grind to a halt");
    atexit_f(PowerArmor_destroy_PowerDownSoundDO_SC);
}
}   // namespace f4m_1429b35e0

// @f4 0x1429b3610
// PowerArmor::`dynamic initializer for 'PreventArmorDamage_SC''   powerarmor_shared.cpp:37
namespace f4m_1429b3620 {
extern unsigned char PowerArmor_PreventArmorDamage_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PreventArmorDamage_SC();

void PowerArmor_init_PreventArmorDamage_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventArmorDamage_SC, "PowerArmorPreventArmorDamageKeyword_DO", 4, "If this keyword is present on an actor, power armor they wear will never take damage");
    atexit_f(PowerArmor_destroy_PreventArmorDamage_SC);
}
}   // namespace f4m_1429b3620

// @f4 0x1429b3650
// PowerArmor::`dynamic initializer for 'PreventCoreStealingKeywordDO_SC''   powerarmor_shared.cpp:36
namespace f4m_1429b3660 {
extern unsigned char PowerArmor_PreventCoreStealingKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PreventCoreStealingKeywordDO_SC();

void PowerArmor_init_PreventCoreStealingKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventCoreStealingKeywordDO_SC, "PowerArmorPreventCoreStealingKeyword_DO", 4, "If this keyword is present on an actor's armor the player will be unable to steal their fusion core");
    atexit_f(PowerArmor_destroy_PreventCoreStealingKeywordDO_SC);
}
}   // namespace f4m_1429b3660

// @f4 0x1429b3690
// PowerArmor::`dynamic initializer for 'PreventExitTriggerKeywordDO_SC''   powerarmor_shared.cpp:38
namespace f4m_1429b36a0 {
extern unsigned char PowerArmor_PreventExitTriggerKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PreventExitTriggerKeywordDO_SC();

void PowerArmor_init_PreventExitTriggerKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventExitTriggerKeywordDO_SC, "PowerArmorPreventExitTriggerKeyword_DO", 4, "If this keyword is present on a trigger, nobody will be able to exit power armor inside the trigger");
    atexit_f(PowerArmor_destroy_PreventExitTriggerKeywordDO_SC);
}
}   // namespace f4m_1429b36a0

// @f4 0x142b5b030
// PowerArmor::`dynamic atexit destructor for 'ArmorKeywordDO_SC''
namespace f4m_142b5b040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_ArmorKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_ArmorKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_ArmorKeywordDO_SC); }
}   // namespace f4m_142b5b040

// @f4 0x142b5b040
// PowerArmor::`dynamic atexit destructor for 'BatteryAutoLoadSoundDO_SC''
namespace f4m_142b5b050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryAutoLoadSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryAutoLoadSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryAutoLoadSoundDO_SC); }
}   // namespace f4m_142b5b050

// @f4 0x142b5b050
// PowerArmor::`dynamic atexit destructor for 'BatteryCritcalSoundDO_SC''
namespace f4m_142b5b060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryCritcalSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryCritcalSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryCritcalSoundDO_SC); }
}   // namespace f4m_142b5b060

// @f4 0x142b5b060
// PowerArmor::`dynamic atexit destructor for 'BatteryDamageRateValueDO_SC''
namespace f4m_142b5b070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDamageRateValueDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryDamageRateValueDO_SC_2() { BGSDefaultObject_dtor(&PowerArmor_BatteryDamageRateValueDO_SC); }
}   // namespace f4m_142b5b070

// @f4 0x142b5b070
// PowerArmor::`dynamic atexit destructor for 'BatteryDepletedSoundDO_SC''
namespace f4m_142b5b080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDepletedSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryDepletedSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDepletedSoundDO_SC); }
}   // namespace f4m_142b5b080

// @f4 0x142b5b080
// PowerArmor::`dynamic atexit destructor for 'BatteryDrainSoundDO_SC''
namespace f4m_142b5b090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDrainSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryDrainSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDrainSoundDO_SC); }
}   // namespace f4m_142b5b090

// @f4 0x142b5b090
// PowerArmor::`dynamic atexit destructor for 'BatteryKeywordDO_SC''
namespace f4m_142b5b0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryKeywordDO_SC); }
}   // namespace f4m_142b5b0a0

// @f4 0x142b5b0a0
// PowerArmor::`dynamic atexit destructor for 'BatteryMaximumSoundDO_SC''
namespace f4m_142b5b0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryMaximumSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryMaximumSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryMaximumSoundDO_SC); }
}   // namespace f4m_142b5b0b0

// @f4 0x142b5b0b0
// PowerArmor::`dynamic atexit destructor for 'BatteryRechargeSoundDO_SC''
namespace f4m_142b5b0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryRechargeSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryRechargeSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryRechargeSoundDO_SC); }
}   // namespace f4m_142b5b0c0

// @f4 0x142b5b0c0
// PowerArmor::`dynamic atexit destructor for 'CombatStyleDO_SC''
namespace f4m_142b5b0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CombatStyleDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CombatStyleDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CombatStyleDO_SC); }
}   // namespace f4m_142b5b0d0

// @f4 0x142b5b0d0
// PowerArmor::`dynamic atexit destructor for 'CoreEjectCountdownSoundDO_SC''
namespace f4m_142b5b0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectCountdownSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CoreEjectCountdownSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectCountdownSoundDO_SC); }
}   // namespace f4m_142b5b0e0

// @f4 0x142b5b0e0
// PowerArmor::`dynamic atexit destructor for 'CoreEjectCountdownStartSoundDO_SC''
namespace f4m_142b5b0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectCountdownStartSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CoreEjectCountdownStartSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectCountdownStartSoundDO_SC); }
}   // namespace f4m_142b5b0f0

// @f4 0x142b5b0f0
// PowerArmor::`dynamic atexit destructor for 'CoreEjectSoundDO_SC''
namespace f4m_142b5b100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CoreEjectSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectSoundDO_SC); }
}   // namespace f4m_142b5b100

// @f4 0x142b5b100
// PowerArmor::`dynamic atexit destructor for 'DefaultBatteryObject_SC''
namespace f4m_142b5b110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultBatteryObject_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_DefaultBatteryObject_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultBatteryObject_SC); }
}   // namespace f4m_142b5b110

// @f4 0x142b5b110
// PowerArmor::`dynamic atexit destructor for 'DefaultFrameDO_SC''
namespace f4m_142b5b120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultFrameDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_DefaultFrameDO_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultFrameDO_SC); }
}   // namespace f4m_142b5b120

// @f4 0x142b5b120
// PowerArmor::`dynamic atexit destructor for 'DefaultFrameFurnitureDO_SC''
namespace f4m_142b5b130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultFrameFurnitureDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_DefaultFrameFurnitureDO_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultFrameFurnitureDO_SC); }
}   // namespace f4m_142b5b130

// @f4 0x142b5b130
// PowerArmor::`dynamic atexit destructor for 'FrameKeywordDO_SC''
namespace f4m_142b5b140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FrameKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FrameKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FrameKeywordDO_SC); }
}   // namespace f4m_142b5b140

// @f4 0x142b5b140
// PowerArmor::`dynamic atexit destructor for 'FurnitureKeywordDO_SC''
namespace f4m_142b5b150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FurnitureKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FurnitureKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FurnitureKeywordDO_SC); }
}   // namespace f4m_142b5b150

// @f4 0x142b5b150
// PowerArmor::`dynamic atexit destructor for 'FusionCoreLaunchPerkDO_SC''
namespace f4m_142b5b160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FusionCoreLaunchPerkDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FusionCoreLaunchPerkDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FusionCoreLaunchPerkDO_SC); }
}   // namespace f4m_142b5b160

// @f4 0x142b5b160
// PowerArmor::`dynamic atexit destructor for 'FusionCoreLaunchWeaponDO_SC''
namespace f4m_142b5b170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FusionCoreLaunchWeaponDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FusionCoreLaunchWeaponDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FusionCoreLaunchWeaponDO_SC); }
}   // namespace f4m_142b5b170

// @f4 0x142b5b170
// PowerArmor::`dynamic atexit destructor for 'InteriorHumSoundDO_SC''
namespace f4m_142b5b180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_InteriorHumSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_InteriorHumSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_InteriorHumSoundDO_SC); }
}   // namespace f4m_142b5b180

// @f4 0x142b5b180
// PowerArmor::`dynamic atexit destructor for 'InteriorSoundCategorySnapshot''
namespace f4m_142b5b190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_InteriorSoundCategorySnapshot;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_InteriorSoundCategorySnapshot() { BGSDefaultObject_dtor(&PowerArmor_InteriorSoundCategorySnapshot); }
}   // namespace f4m_142b5b190

// @f4 0x142b5b190
// PowerArmor::`dynamic atexit destructor for 'PipboyLightOverrideDO_SC''
namespace f4m_142b5b1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PipboyLightOverrideDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PipboyLightOverrideDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PipboyLightOverrideDO_SC); }
}   // namespace f4m_142b5b1a0

// @f4 0x142b5b1a0
// PowerArmor::`dynamic atexit destructor for 'PipboyLightOverrideKeywordDO_SC''
namespace f4m_142b5b1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PipboyLightOverrideKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PipboyLightOverrideKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PipboyLightOverrideKeywordDO_SC); }
}   // namespace f4m_142b5b1b0

// @f4 0x142b5b1b0
// PowerArmor::`dynamic atexit destructor for 'PowerArmorLinkedFurnitureKeywordDO_SC''
namespace f4m_142b5b1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PowerArmorLinkedFurnitureKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC); }
}   // namespace f4m_142b5b1c0

// @f4 0x142b5b1c0
// PowerArmor::`dynamic atexit destructor for 'PowerArmorRaceDO_SC''
namespace f4m_142b5b1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerArmorRaceDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PowerArmorRaceDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerArmorRaceDO_SC); }
}   // namespace f4m_142b5b1d0

// @f4 0x142b5b1d0
// PowerArmor::`dynamic atexit destructor for 'PowerDownSoundDO_SC''
namespace f4m_142b5b1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerDownSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PowerDownSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerDownSoundDO_SC); }
}   // namespace f4m_142b5b1e0

// @f4 0x142b5b1e0
// PowerArmor::`dynamic atexit destructor for 'PreventArmorDamage_SC''
namespace f4m_142b5b1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventArmorDamage_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PreventArmorDamage_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventArmorDamage_SC); }
}   // namespace f4m_142b5b1f0

// @f4 0x142b5b1f0
// PowerArmor::`dynamic atexit destructor for 'PreventCoreStealingKeywordDO_SC''
namespace f4m_142b5b200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventCoreStealingKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PreventCoreStealingKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventCoreStealingKeywordDO_SC); }
}   // namespace f4m_142b5b200

// @f4 0x142b5b200
// PowerArmor::`dynamic atexit destructor for 'PreventExitTriggerKeywordDO_SC''
namespace f4m_142b5b210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventExitTriggerKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PreventExitTriggerKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventExitTriggerKeywordDO_SC); }
}   // namespace f4m_142b5b210
