#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c841a0
// StaggerEffect::Instantiate   staggereffect.cpp:74
namespace f4m_140c841b0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d326a8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c841b0_Tls {
    uint32_t prev;
    _140c841b0_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c841b0_Tls() { etMemContextS = prev; }
};

struct _140c841b0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c841b0(void* a, void* b, void* c) {
    _140c841b0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c841b0_Obj* obj = (_140c841b0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d326a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c841b0

// @f4 0x140c84260
// StaggerEffect::CheckTarget   staggereffect.cpp:49
namespace f4m_140c84270 {
// StaggerEffect_CheckTarget: tests a holder's object for a blocking state.

struct Vtbl_140c84270
{
    uint8_t pad[0x600];
    bool (__fastcall *fn)(void *self, int arg);
};

struct Inner_140c84270
{
    Vtbl_140c84270 *table;
    uint8_t pad[0x130 - 8];
    uint32_t flags;
};

struct Holder_140c84270
{
    Inner_140c84270 *first;
};

extern Inner_140c84270 *MagicTarget_GetTargetAsActor(Inner_140c84270 *a);

bool StaggerEffect_CheckTarget(Holder_140c84270 *h)
{
    Inner_140c84270 *a = h->first;
    Inner_140c84270 *b = a ? MagicTarget_GetTargetAsActor(a) : nullptr;
    return b && !b->table->fn(b, 0) && (b->flags & 0x1e0000) != 0x20000;
}
}   // namespace f4m_140c84270

// @f4 0x142a98a00
// `anonymous namespace'::`dynamic initializer for 'staggerRegistrar''   staggereffect.cpp:34
namespace f4m_142a98a10 {
extern unsigned char DAT_145a6ae90[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void StaggerEffect_Instantiate();
void StaggerEffect_CheckTarget();

void init_staggerRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ae90, 33, StaggerEffect_Instantiate, 0, StaggerEffect_CheckTarget);
}
}   // namespace f4m_142a98a10
