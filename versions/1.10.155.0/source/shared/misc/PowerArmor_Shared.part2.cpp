#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b3730
// PowerArmor::`dynamic initializer for 'fWorkbenchMaxPowerArmorDistance''   powerarmor_shared.cpp:74
namespace f4m_1429b3740 {
struct SettingMgr_1429b3740 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429b3740* SettingT_pCollection;
extern uint8_t PowerArmor_fWorkbenchMaxPowerArmorDistance;
void SettingT_InitCollection();
void PowerArmor_destroy_fWorkbenchMaxPowerArmorDistance();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int PowerArmor_init_fWorkbenchMaxPowerArmorDistance() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&PowerArmor_fWorkbenchMaxPowerArmorDistance);
    etMemContextS = prev;
    return atexit_f(PowerArmor_destroy_fWorkbenchMaxPowerArmorDistance);
}
}   // namespace f4m_1429b3740
