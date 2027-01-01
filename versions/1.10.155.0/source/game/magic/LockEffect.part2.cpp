#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c627b0
// LockEffect::Instantiate   lockeffect.cpp:84
namespace f4m_140c627c0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2fed8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c627c0_Tls {
    uint32_t prev;
    _140c627c0_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c627c0_Tls() { etMemContextS = prev; }
};

struct _140c627c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c627c0(void* a, void* b, void* c) {
    _140c627c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c627c0_Obj* obj = (_140c627c0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2fed8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c627c0

// @f4 0x142a96970
// `anonymous namespace'::`dynamic initializer for 'lockRegistrar''   lockeffect.cpp:41
namespace f4m_142a96980 {
extern unsigned char DAT_145a6a4e8[];

void LockEffect_Instantiate();
void CheckLockEffectTarget_f();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lockRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a4e8, 15, LockEffect_Instantiate, 0, CheckLockEffectTarget_f);
}
}   // namespace f4m_142a96980
