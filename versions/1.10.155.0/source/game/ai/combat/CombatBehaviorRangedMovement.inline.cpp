// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorrangedmovement.h"
#include "game/ai/combat/combatblackboard.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::Add<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Add<NiPoint3, float>(NiPoint3, float);
template void CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::AddMember<AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *, unsigned int);
