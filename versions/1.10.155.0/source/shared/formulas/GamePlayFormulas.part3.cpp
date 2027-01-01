#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a30090
// PowerArmor::`dynamic initializer for 'fNewBatteryCapacity''   gameplayformulas.cpp:547
namespace f4m_142a300a0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl PowerArmor_destroy_fNewBatteryCapacity();
extern "C" uint8_t PowerArmor_fNewBatteryCapacity[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a300a0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &PowerArmor_fNewBatteryCapacity);
    etMemContextS = prev;
    atexit_f(PowerArmor_destroy_fNewBatteryCapacity);
}
}   // namespace f4m_142a300a0

// @f4 0x142a32b70
// `dynamic initializer for 'fPowerArmorLowBatterySoundThreshold''   gameplayformulas.cpp:561
namespace f4m_142a32b80 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPowerArmorLowBatterySoundThreshold();
extern "C" uint8_t fPowerArmorLowBatterySoundThreshold_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a32b80() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fPowerArmorLowBatterySoundThreshold_f);
    etMemContextS = prev;
    atexit_f(destroy_fPowerArmorLowBatterySoundThreshold);
}
}   // namespace f4m_142a32b80

// @f4 0x142a32be0
// PowerArmor::`dynamic initializer for 'fPowerArmorNPCArmorDamageMultiplier''   gameplayformulas.cpp:548
namespace f4m_142a32bf0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl PowerArmor_destroy_fPowerArmorNPCArmorDamageMultiplier();
extern "C" uint8_t PowerArmor_fPowerArmorNPCArmorDamageMultiplier[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a32bf0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &PowerArmor_fPowerArmorNPCArmorDamageMultiplier);
    etMemContextS = prev;
    atexit_f(PowerArmor_destroy_fPowerArmorNPCArmorDamageMultiplier);
}
}   // namespace f4m_142a32bf0

// @f4 0x142a32c50
// PowerArmor::`dynamic initializer for 'fPowerArmorPCArmorDamageMultiplier''   gameplayformulas.cpp:549
namespace f4m_142a32c60 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t PowerArmor_fPowerArmorPCArmorDamageMultiplier;

void SettingT_InitCollection();
void SettingDestructor_fPowerArmorPCArmorDamageMultiplier();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int PowerArmor_init_fPowerArmorPCArmorDamageMultiplier()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&PowerArmor_fPowerArmorPCArmorDamageMultiplier);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fPowerArmorPCArmorDamageMultiplier);
}
}   // namespace f4m_142a32c60
