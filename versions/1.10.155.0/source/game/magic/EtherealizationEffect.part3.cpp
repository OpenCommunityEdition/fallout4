#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x140c5d4f0
// EtherealizationEffect::Instantiate   etherealizationeffect.cpp:71
namespace f4m_140c5d500 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2f268[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5d500_Tls {
    uint32_t prev;
    _140c5d500_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5d500_Tls() { etMemContextS = prev; }
};

struct _140c5d500_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5d500(void* a, void* b, void* c) {
    _140c5d500_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5d500_Obj* obj = (_140c5d500_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2f268;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5d500

// @f4 0x142a95e50
// `anonymous namespace'::`dynamic initializer for 'ehterealizeRegistrar''   etherealizationeffect.cpp:28
namespace f4m_142a95e60 {
extern unsigned char DAT_145a6a320[];

void ActiveEffect_CheckTargetActorsOnly();
void EtherealizationEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_ehterealizeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a320, 41, EtherealizationEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a95e60
