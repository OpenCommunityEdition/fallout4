#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x14089b0b0
// CombatBehaviorContext<CombatBehaviorContextThrow>::CombatBehaviorContext<CombatBehaviorContextThrow>
namespace f4m_14089b0c0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14089b0c0

// @f4 0x14089b120
// CombatBehaviorStaticBlackboard<CombatBehaviorContextThrow,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextThrow,CombatBehaviorContextBase>
namespace f4m_14089b130 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14089b130
