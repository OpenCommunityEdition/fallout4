#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x1419bd950
// hkbPoseMatchingGenerator::createInternalState   hkbposematchinggeneratorinternalstate.cpp:16
namespace f4m_1419bd960 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* DAT_142dc27e0;

struct ThreadContext_1419bd960
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable_1419bd960
{
    void* unk00;
    void* (*unk08)(void* allocator, uint32_t size);
};

struct State_1419bd960
{
    void* vtable;
    uint32_t flags;
};

void* hkbPoseMatchingGenerator_createInternalState()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext_1419bd960* context = (ThreadContext_1419bd960*)tls;
    AllocatorVtable_1419bd960* vtable = *(AllocatorVtable_1419bd960**)context->allocator;
    State_1419bd960* state = (State_1419bd960*)vtable->unk08(context->allocator, 0x28);
    if (state != 0)
    {
        state->flags = 0xffff0001;
        state->vtable = &DAT_142dc27e0;
        return state;
    }
    return 0;
}
}   // namespace f4m_1419bd960

// @f4 0x1419bd9a0
// hkbPoseMatchingGenerator::getInternalState   hkbposematchinggeneratorinternalstate.cpp:21
namespace f4m_1419bd9b0 {
void hkbPoseMatchingGenerator_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0x114);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0x118);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0x11c);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 0x120);
  *(uint8_t *)(argument2 + 0x20) = *(uint8_t *)(argument1 + 0x124);
  return;
}
}   // namespace f4m_1419bd9b0

// @f4 0x1419bd9e0
// hkbPoseMatchingGenerator::setInternalState   hkbposematchinggeneratorinternalstate.cpp:32
namespace f4m_1419bd9f0 {
void hkbPoseMatchingGenerator_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0x114) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0x118) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0x11c) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 0x120) = *(uint32_t *)(argument2 + 0x1c);
  *(uint8_t *)(argument1 + 0x124) = *(uint8_t *)(argument2 + 0x20);
  return;
}
}   // namespace f4m_1419bd9f0

// @f4 0x1419bda10
// hkbPoseMatchingGeneratorInternalState::operator new   hkbposematchinggeneratorinternalstate.h:24
namespace f4m_1419bda20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbPoseMatchingGeneratorInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419bda20
