#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140c58a30
// CommandSummonedEffect::Instantiate   commandsummonedeffect.cpp:86
namespace f4m_140c58a40 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2df58[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c58a40_Tls {
    uint32_t prev;
    _140c58a40_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c58a40_Tls() { etMemContextS = prev; }
};

struct _140c58a40_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c58a40(void* a, void* b, void* c) {
    _140c58a40_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c58a40_Obj* obj = (_140c58a40_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2df58;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c58a40

// @f4 0x140c58af0
// CommandSummonedEffect::Start   commandsummonedeffect.cpp:75
namespace f4m_140c58b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
    void CommandSummonedEffect_Start();
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* MagicTarget_GetTargetAsActor(void*);
void* Actor_TransferCommandedActor(void*, void*);

void Object::CommandSummonedEffect_Start()
{
    Object2* __restrict value4;
    {
        void* tmp;
        int tmp2;
        tmp = 0;
        tmp2 = (this->m38);
        BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
        void* result2 = MagicTarget_GetTargetAsActor(this->m58);
        value4 = (Object2*)tmp;
        Actor_TransferCommandedActor(result2, tmp);
    }
    if (value4)
    {
        Object3* sub = (Object3*)&value4->m20;
        if ((((_InterlockedExchangeAdd((long*)&sub->m8, -1)) - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}
}   // namespace f4m_140c58b00

// @f4 0x142a94d70
// `anonymous namespace'::`dynamic initializer for 'commandSummonedRegistrar''   commandsummonedeffect.cpp:61
namespace f4m_142a94d80 {
extern unsigned char DAT_145a6a050[];

void CommandSummonedEffect_Instantiate();
void CheckCommandSummonedTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_commandSummonedRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a050, 10, CommandSummonedEffect_Instantiate, 0, CheckCommandSummonedTarget);
}
}   // namespace f4m_142a94d80
