#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419be8b0
// hkbGeneratorTransitionEffect::createInternalState   hkbgeneratortransitioneffectinternalstate.cpp:16
namespace f4m_1419be8c0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* DAT_142de98a0;

struct ThreadContext_1419be8c0
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable_1419be8c0
{
    void* unk00;
    void* (*allocate)(void* allocator, uint32_t size);
};

struct State_1419be8c0
{
    void* vtable;
    uint32_t flags;
};

void* hkbGeneratorTransitionEffect_createInternalState()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext_1419be8c0* context = (ThreadContext_1419be8c0*)tls;
    AllocatorVtable_1419be8c0* vtable = *(AllocatorVtable_1419be8c0**)context->allocator;
    State_1419be8c0* state = (State_1419be8c0*)vtable->allocate(context->allocator, 0x28);
    if (state != 0)
    {
        state->flags = 0xffff0001;
        state->vtable = &DAT_142de98a0;
        return state;
    }
    return 0;
}
}   // namespace f4m_1419be8c0

// @f4 0x1419be900
// hkbGeneratorTransitionEffect::getInternalState   hkbgeneratortransitioneffectinternalstate.cpp:21
namespace f4m_1419be910 {
void hkbGeneratorTransitionEffect_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0xbc);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0xc0);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0xc4);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 200);
  *(uint8_t *)(argument2 + 0x20) = *(uint8_t *)(argument1 + 0xcc);
  *(uint8_t *)(argument2 + 0x21) = *(uint8_t *)(argument1 + 0xcd);
  *(uint8_t *)(argument2 + 0x22) = *(uint8_t *)(argument1 + 0xce);
  *(uint8_t *)(argument2 + 0x23) = *(uint8_t *)(argument1 + 0xcf);
  *(uint8_t *)(argument2 + 0x24) = *(uint8_t *)(argument1 + 0xd0);
  *(uint8_t *)(argument2 + 0x25) = *(uint8_t *)(argument1 + 0xd1);
  return;
}
}   // namespace f4m_1419be910

// @f4 0x1419be970
// hkbGeneratorTransitionEffect::setInternalState   hkbgeneratortransitioneffectinternalstate.cpp:37
namespace f4m_1419be980 {
void hkbGeneratorTransitionEffect_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0xbc) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0xc0) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument2 + 0x1c);
  *(uint8_t *)(argument1 + 0xcc) = *(uint8_t *)(argument2 + 0x20);
  *(uint8_t *)(argument1 + 0xcd) = *(uint8_t *)(argument2 + 0x21);
  *(uint8_t *)(argument1 + 0xce) = *(uint8_t *)(argument2 + 0x22);
  *(uint8_t *)(argument1 + 0xcf) = *(uint8_t *)(argument2 + 0x23);
  *(uint8_t *)(argument1 + 0xd0) = *(uint8_t *)(argument2 + 0x24);
  *(uint8_t *)(argument1 + 0xd1) = *(uint8_t *)(argument2 + 0x25);
  return;
}
}   // namespace f4m_1419be980

// @f4 0x1419be9e0
// hkbGeneratorTransitionEffectInternalState::hkbGeneratorTransitionEffectInternalState   hkbgeneratortransitioneffectinternalstate.h:26
namespace f4m_1419be9f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142de98a0[];

Object* hkbGeneratorTransitionEffectInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de98a0;
    return apArg1;
}
}   // namespace f4m_1419be9f0
