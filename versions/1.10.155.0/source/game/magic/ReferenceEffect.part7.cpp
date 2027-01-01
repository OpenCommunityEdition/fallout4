#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "NiObject.h"
#include <float.h>

// @f4 0x140c7cbc0
// ConcreteTempEffectFactory<ReferenceEffect,8>::ConcreteTempEffectFactory<ReferenceEffect,8>   bstempeffect.h:89
namespace f4m_140c7cbd0 {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char DAT_142d31840[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d31840, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 8).
void** ConcreteTempEffectFactory_ctor(void** object)
{
    object[0] = DAT_142d31840;
    ITempEffectFactory_RegisterFactory(8, object);
    return object;
}
}   // namespace f4m_140c7cbd0

// @f4 0x140c7cc30
// ConcreteTempEffectFactory<ReferenceEffect,8>::~ConcreteTempEffectFactory<ReferenceEffect,8>   bstempeffect.h:96
namespace f4m_140c7cc40 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142d31840[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d31840);
    ITempEffectFactory_UnregisterFactory(8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c7cc40
