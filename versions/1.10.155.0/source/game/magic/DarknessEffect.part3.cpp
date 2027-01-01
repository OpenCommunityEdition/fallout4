#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x140c5a080
// DarknessEffect::Instantiate   darknesseffect.cpp:86
namespace f4m_140c5a090 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2e598[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5a090_Tls {
    uint32_t prev;
    _140c5a090_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5a090_Tls() { etMemContextS = prev; }
};

struct _140c5a090_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5a090(void* a, void* b, void* c) {
    _140c5a090_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5a090_Obj* obj = (_140c5a090_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2e598;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5a090

// @f4 0x140c5a1f0
// DarknessEffect::Finish   darknesseffect.cpp:64
namespace f4m_140c5a200 {
struct Menu;
struct MenuSource;
struct Movie;
struct MovieTarget;
struct MovieProperty;

struct MovieDispatch {
    void* movieMethods[140];
    MovieTarget* (*getTarget)(Movie*);
};

struct PropertyProvider;

struct PropertyDispatch {
    void* destroy;
    float (*readNumber)(PropertyProvider*, const MovieProperty*);
};

struct PropertyProvider {
    const PropertyDispatch* dispatch;
};

struct Movie {
    const MovieDispatch* dispatch;
    std::aligned_storage<0x50, 8>::type movieState;
    PropertyProvider properties;
};

struct Menu {
    std::aligned_storage<0x58, 8>::type menuState;
    MenuSource* source;
    std::aligned_storage<0x38, 8>::type propertyState;
    const MovieProperty* property;
};

void ValueModifierEffect_Finish(Menu*);
Movie* MagicTarget_GetTargetAsActor(MenuSource*);
void BSShaderManager_RecursiveSetForcedDarkness(MovieTarget*, float);

void DarknessEffect_Finish(Menu* menu)
{
    ValueModifierEffect_Finish(menu);
    if (menu->source) {
        Movie* movie = MagicTarget_GetTargetAsActor(menu->source);
        if (movie && movie->dispatch->getTarget(movie)) {
            const float percent = movie->properties.dispatch->readNumber(&movie->properties, menu->property);
            float opacity = 1.0f - percent * 0.01f;
            if (!(opacity >= 0.0f))
                opacity = 0.0f;
            else if (opacity > 1.0f)
                opacity = 1.0f;
            BSShaderManager_RecursiveSetForcedDarkness(movie->dispatch->getTarget(movie), opacity);
        }
    }
}
}   // namespace f4m_140c5a200

// @f4 0x142a95370
// `anonymous namespace'::`dynamic initializer for 'darknessRegistrar''   darknesseffect.cpp:29
namespace f4m_142a95380 {
extern unsigned char DAT_145a6a140[];

void ActiveEffect_CheckTargetActorsOnly();
void DarknessEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_darknessRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a140, 13, DarknessEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a95380
