#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x140c59230
// CureEffect::InstantiateCureAddiction   cureeffect.cpp:100
namespace f4m_140c59240 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class MagicItem;
class ActiveEffectBase_FUN_140c4e360 {
public:
    ActiveEffectBase_FUN_140c4e360(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class CureEffect : public ActiveEffectBase_FUN_140c4e360 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    CureEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_FUN_140c4e360(caster, target, effect), flags98(10), flags9c(0xffffffff) {}
    virtual ~CureEffect() {}
    uint32_t flags98;
    uint32_t flags9c;
};

CureEffect* CureEffect_InstantiateCureAddiction(void* caster, void* target, void* effect)
{
    ContextSave context(0x5c);
    CureEffect* result = new CureEffect(caster, target, effect);
    context.Restore();
    return result;
}
}   // namespace f4m_140c59240

// @f4 0x142a94f40
// `anonymous namespace'::`dynamic initializer for 'cureAddictionRegistrar''   cureeffect.cpp:30
namespace f4m_142a94f50 {
extern unsigned char DAT_145a6a0a2[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureAddiction();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureAddictionRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a2, 28, CureEffect_InstantiateCureAddiction, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94f50

// @f4 0x142a94f70
// `anonymous namespace'::`dynamic initializer for 'cureDiseaseRegistrar''   cureeffect.cpp:28
namespace f4m_142a94f80 {
extern unsigned char DAT_145a6a0a0[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureDisease();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureDiseaseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a0, 3, CureEffect_InstantiateCureDisease, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94f80

// @f4 0x142a94fa0
// `anonymous namespace'::`dynamic initializer for 'cureParalysisRegistrar''   cureeffect.cpp:29
namespace f4m_142a94fb0 {
extern unsigned char DAT_145a6a0a1[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureParalysis();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureParalysisRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a1, 27, CureEffect_InstantiateCureParalysis, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94fb0

// @f4 0x142a94fd0
// `anonymous namespace'::`dynamic initializer for 'curePoisonRegistrar''   cureeffect.cpp:31
namespace f4m_142a94fe0 {
extern unsigned char DAT_145a6a0a3[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCurePoison();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_curePoisonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a3, 29, CureEffect_InstantiateCurePoison, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94fe0
