#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5390
// hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>::hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de53a0 {
struct Obj_141de53a0
{
    void* hkArray_ctor();
};

void* Obj_141de53a0::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141de53a0

// @f4 0x141de53a0
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::hkArrayBase<hkbStateMachine::ActiveTransitionInfo>   hkarray.h:291
namespace f4m_141de53b0 {
struct Obj_141de53b0
{
    void* hkArrayBase_ctor();
};

void* Obj_141de53b0::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141de53b0

// @f4 0x141de5460
// hkbManualSelectorGeneratorInternalState::operator delete   hkbmanualselectorgeneratorinternalstate.h:24
namespace f4m_141de5470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbManualSelectorGeneratorInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5470
