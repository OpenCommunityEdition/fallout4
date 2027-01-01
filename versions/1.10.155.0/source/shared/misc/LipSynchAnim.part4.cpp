#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b2900
// `anonymous namespace'::`dynamic initializer for 'fDialogueHeadRollExaggeration''   lipsynchanim.cpp:221
namespace f4m_1429b2910 {
struct SettingMgr_1429b2910 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429b2910* SettingT_pCollection;
extern uint8_t DAT_1436da0a0;
void SettingT_InitCollection();
void destroy_fDialogueHeadRollExaggeration();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_fDialogueHeadRollExaggeration() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&DAT_1436da0a0);
    etMemContextS = prev;
    return atexit_f(destroy_fDialogueHeadRollExaggeration);
}
}   // namespace f4m_1429b2910
