#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1410dd130
// CombatBehaviorContext<CombatBehaviorEquipContext>::CombatBehaviorContext<CombatBehaviorEquipContext>
namespace f4m_1410dd140 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410dd140

// @f4 0x1410dd230
// CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext,CombatBehaviorContextBase>
namespace f4m_1410dd240 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410dd240
