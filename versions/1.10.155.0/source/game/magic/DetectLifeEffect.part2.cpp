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

// @f4 0x140c5a960
// DetectLifeEffect::CheckTarget   detectlifeeffect.cpp:53
namespace f4m_140c5a970 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char DetectLifeEffect_CheckTarget(Object* apThis)
{
	unsigned __int64 v0 = apThis->u8;
	if (v0)
	{
	if (v0 == TESObjectREFR_pPlayerRefr)
	{
	unsigned __int64 v1 = apThis->u0;
	if (v1)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v1);
	if (r0)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c5a970

// @f4 0x142a954f0
// `dynamic initializer for 'DetectLifeEffect::Registrar''   detectlifeeffect.cpp:84
namespace f4m_142a95500 {
extern unsigned char DetectLifeEffect_Registrar[];

void DetectLifeEffect_CheckTarget();
void DetectLifeEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_Registrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DetectLifeEffect_Registrar, 19, DetectLifeEffect_Instantiate, 0, DetectLifeEffect_CheckTarget);
}
}   // namespace f4m_142a95500
