#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c83220
// SlowTimeEffect::Instantiate   slowtimeeffect.cpp:135
namespace f4m_140c83230 {
extern __declspec(thread) uint32_t etMemContextS;

void ScriptEffect_ctor(void* effect, void* caster, void* spell, void* item);
extern unsigned char DAT_142d32258[];
extern unsigned char DAT_142d32338[];
extern char* DAT_1458d0898;
void* BSTEventSource_RegisterSink(void* source, void* sink);

struct MenuSink {
    void* vtbl;
};

struct ActiveEffect {
    void* vtbl;
    uint8_t pad8[0xa0];
    MenuSink menuSink;
    uint32_t activeSound;
    uint8_t soundLevel;
    uint8_t soundLevel_hi;
    uint8_t padb6[0x2];
    uint32_t updateStatus;
    bool shouldBlockEffect;
};

struct ContextGuard {
    uint32_t saved;
    ContextGuard(uint32_t value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

ActiveEffect* SlowTimeEffect_Instantiate(void* apCaster, void* apSpell, void* apEffect)
{
    ContextGuard guard(0x5c);
    ActiveEffect* effect = (ActiveEffect*)MemoryManager::Instance().Allocate(0xc0, 0, false);
    if (effect) {
        ScriptEffect_ctor(effect, apCaster, apSpell, apEffect);
        effect->vtbl = DAT_142d32258;
        MenuSink* sub = &effect->menuSink;
        sub->vtbl = DAT_142d32338;
        effect->activeSound = 0xffffffff;
        effect->soundLevel = 0;
        effect->soundLevel_hi = 0;
        effect->updateStatus = 0;
        effect->shouldBlockEffect = false;
        BSTEventSource_RegisterSink(DAT_1458d0898 + 0x18, sub);
    }
    return effect;
}
}   // namespace f4m_140c83230
