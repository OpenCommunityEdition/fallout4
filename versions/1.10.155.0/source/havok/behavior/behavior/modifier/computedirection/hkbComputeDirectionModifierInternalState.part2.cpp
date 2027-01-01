#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fca3b0
// hkbComputeDirectionModifier::getInternalState   hkbcomputedirectionmodifierinternalstate.cpp:21
namespace f4m_141fca3c0 {
struct Source
{
    uint8_t unknown000[0x70];
    __m128 unknown070;
    uint32_t unknown080;
    uint32_t unknown084;
    uint8_t unknown088[0x9];
    uint8_t unknown091;
};

struct Destination
{
    uint8_t unknown000[0x10];
    __m128 unknown010;
    uint32_t unknown020;
    uint32_t unknown024;
    uint8_t unknown028;
};

void hkbComputeDirectionModifier_getInternalState(const Source* source, Destination* destination)
{
    destination->unknown010 = source->unknown070;
    destination->unknown020 = source->unknown080;
    destination->unknown024 = source->unknown084;
    destination->unknown028 = source->unknown091;
}
}   // namespace f4m_141fca3c0

// @f4 0x141fca3e0
// hkbComputeDirectionModifier::setInternalState   hkbcomputedirectionmodifierinternalstate.cpp:31
namespace f4m_141fca3f0 {
struct Source_141fca3f0
{
    uint8_t unk00[0x10];   
    uint8_t vec10[0x10];   
    uint32_t unk20;        
    uint32_t unk24;        
    uint8_t unk28;         
};

struct Dest_141fca3f0
{
    uint8_t unk00[0x70];   
    uint8_t vec70[0x10];   
    uint32_t unk80;        
    uint32_t unk84;        
    uint8_t unk88[9];      
    uint8_t unk91;         
};

void hkbComputeDirectionModifier_setInternalState(Dest_141fca3f0* dest, Source_141fca3f0* src)
{
    __m128 vec = _mm_load_ps((const float*)&src->vec10[0]);
    _mm_store_ps((float*)&dest->vec70[0], vec);
    dest->unk80 = src->unk20;
    dest->unk84 = src->unk24;
    dest->unk91 = src->unk28;
}
}   // namespace f4m_141fca3f0
