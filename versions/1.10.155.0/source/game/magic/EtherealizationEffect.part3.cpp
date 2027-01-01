#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x142a95e50
// `anonymous namespace'::`dynamic initializer for 'ehterealizeRegistrar''   etherealizationeffect.cpp:28
namespace f4m_142a95e60 {
extern unsigned char DAT_145a6a320[];

void ActiveEffect_CheckTargetActorsOnly();
void EtherealizationEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_ehterealizeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a320, 41, EtherealizationEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a95e60
