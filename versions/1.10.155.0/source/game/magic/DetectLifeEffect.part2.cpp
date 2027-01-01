#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c5a940
// DetectLifeEffect::CheckCustomSkillUseConditions   detectlifeeffect.cpp:72
namespace f4m_140c5a950 {
uint64_t MagicTarget_GetTargetAsActor(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t TESObjectREFR_pPlayerRefr;

bool DetectLifeEffect_CheckCustomSkillUseConditions(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = MagicTarget_GetTargetAsActor(value1, arg2, arg3, arg4);
    const uint64_t value3 = TESObjectREFR_pPlayerRefr;
    return value2 != value3;
}
}   // namespace f4m_140c5a950
