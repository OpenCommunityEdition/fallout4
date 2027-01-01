// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorrangedgun.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatptr.h"

template CombatPtr::operator CombatBehaviorGunReload *() const;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<IndexChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunBurstFire>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunFire>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunFireCharge>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunReload>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveBurstFire>();
