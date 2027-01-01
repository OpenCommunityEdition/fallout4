#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140c76e10
// NightEyeEffect::Instantiate   nighteyeeffect.cpp:84
namespace f4m_140c76e20 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d30a78[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c76e20_Tls {
    uint32_t prev;
    _140c76e20_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c76e20_Tls() { etMemContextS = prev; }
};

struct _140c76e20_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c76e20(void* a, void* b, void* c) {
    _140c76e20_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c76e20_Obj* obj = (_140c76e20_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d30a78;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c76e20

// @f4 0x142a97390
// `anonymous namespace'::`dynamic initializer for 'nighteyeRegistrar''   nighteyeeffect.cpp:30
namespace f4m_142a973a0 {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* table, uint32_t id, void* first, void* unused, void* second);
void NightEyeEffect_Instantiate();
void ActiveEffect_CheckTargetActorsOnly();
extern char DAT_145a6ab08[];

// Registers entry 14 of the table at 0x145a6ab08 with its two handlers; runs once at startup.
void init_nighteyeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ab08, 14, NightEyeEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a973a0
