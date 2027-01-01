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
