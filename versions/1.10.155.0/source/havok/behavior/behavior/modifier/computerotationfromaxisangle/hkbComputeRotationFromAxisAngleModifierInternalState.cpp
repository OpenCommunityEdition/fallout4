#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fcaa80
// hkbComputeRotationFromAxisAngleModifier::createInternalState   hkbcomputerotationfromaxisanglemodifierinternalstate.cpp:16
namespace f4m_141fcaa90 {
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long);
extern "C" char DAT_142e4d308;

struct Allocator
{
    virtual void* vf0();
    virtual void* allocate(unsigned int size);
};

struct ThreadData
{
    char m_padding[0x58];
    Allocator* m_allocator;
};

struct InternalState
{
    void* m_vtable;
    unsigned int m_flags;
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
    virtual void* createInternalState();
};

// src: PC_PDB_2019 0x141fcaa90
void* hkbComputeRotationFromAxisAngleModifier::createInternalState()
{
    ThreadData* data = (ThreadData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* state = data->m_allocator->allocate(0x20);
    if (state)
    {
        ((InternalState*)state)->m_flags = 0xffff0001;
        ((InternalState*)state)->m_vtable = &DAT_142e4d308;
        return state;
    }
    return state;
}
}   // namespace f4m_141fcaa90

// @f4 0x141fcaad0
// hkbComputeRotationFromAxisAngleModifier::getInternalState   hkbcomputerotationfromaxisanglemodifierinternalstate.cpp:21
namespace f4m_141fcaae0 {
struct Source_141fcaae0
{
    uint8_t unk00[0x60];   
    __m128 value;          
};

struct Dest_141fcaae0
{
    uint8_t unk00[0x10];   
    __m128 value;          
};

void hkbComputeRotationFromAxisAngleModifier_getInternalState(Source_141fcaae0* src, Dest_141fcaae0* dst)
{
    dst->value = src->value;
}
}   // namespace f4m_141fcaae0

// @f4 0x141fcaae0
// hkbComputeRotationFromAxisAngleModifier::setInternalState   hkbcomputerotationfromaxisanglemodifierinternalstate.cpp:28
namespace f4m_141fcaaf0 {
struct Target_141fcaaf0
{
    uint8_t unk00[0x60];   
    __m128 value;          
};

void hkbComputeRotationFromAxisAngleModifier_setInternalState(Target_141fcaaf0* target, const uint8_t* source)
{
    target->value = *reinterpret_cast<const __m128*>(source + 0x10);
}
}   // namespace f4m_141fcaaf0

// @f4 0x141fcaaf0
// hkbComputeRotationFromAxisAngleModifierInternalState::hkbComputeRotationFromAxisAngleModifierInternalState   hkbcomputerotationfromaxisanglemodifierinternalstate.h:26
namespace f4m_141fcab00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4d308[];

Object* hkbComputeRotationFromAxisAngleModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4d308;
    return apArg1;
}
}   // namespace f4m_141fcab00

// @f4 0x141fcab10
// hkbComputeRotationFromAxisAngleModifierInternalState::operator new   hkbcomputerotationfromaxisanglemodifierinternalstate.h:24
namespace f4m_141fcab20 {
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

void hkbComputeRotationFromAxisAngleModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcab20
