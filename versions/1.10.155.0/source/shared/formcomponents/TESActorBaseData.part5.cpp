#include "f4_common.h"


// @f4 0x1429ab340
// `dynamic initializer for 'TESActorBaseData::fAlignGoodMinKarma''   tesactorbasedata.cpp:91
namespace f4m_1429ab350 {
struct SettingMgr_1429ab350 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429ab350* SettingT_pCollection;
extern uint8_t TESActorBaseData_fAlignGoodMinKarma;
void SettingT_InitCollection();
void destroy_fAlignGoodMinKarma();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_fAlignGoodMinKarma() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&TESActorBaseData_fAlignGoodMinKarma);
    etMemContextS = prev;
    return atexit_f(destroy_fAlignGoodMinKarma);
}
}   // namespace f4m_1429ab350
