#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <atomic>
#include <windows.h>
#include <emmintrin.h>

// @f4 0x141189db0
// CombatBehaviorContext<CombatBehaviorContextBow>::CombatBehaviorContext<CombatBehaviorContextBow>
namespace f4m_141189dc0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141189dc0

// @f4 0x141189dd0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextBow,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextBow,CombatBehaviorContextBase>
namespace f4m_141189de0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141189de0
