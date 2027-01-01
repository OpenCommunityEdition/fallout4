#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb2e0
// hkbDelayedModifier::getInternalState   hkbdelayedmodifierinternalstate.cpp:21
namespace f4m_141fcb2f0 {
struct Source_141fcb2f0
{
    uint8_t unk00[0x68];   
    uint32_t value;        
    uint8_t flag;          
};

struct Dest_141fcb2f0
{
    uint8_t unk00[0x10];   
    uint32_t value;        
    uint8_t flag;          
};

void hkbDelayedModifier_getInternalState(const Source_141fcb2f0* source, Dest_141fcb2f0* dest)
{
    dest->value = source->value;
    dest->flag = source->flag;
}
}   // namespace f4m_141fcb2f0

// @f4 0x141fcb300
// hkbDelayedModifier::setInternalState   hkbdelayedmodifierinternalstate.cpp:29
namespace f4m_141fcb310 {
struct Source_141fcb310
{
    uint8_t unk00[0x10];
    uint32_t value;      
    uint8_t flag;        
};

struct Dest_141fcb310
{
    uint8_t unk00[0x68];
    uint32_t value;      
    uint8_t flag;        
};

void hkbDelayedModifier_setInternalState(Dest_141fcb310* dest, const Source_141fcb310* source)
{
    dest->value = source->value;
    dest->flag = source->flag;
}
}   // namespace f4m_141fcb310
