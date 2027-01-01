#include "bsmain/setting.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorrangedbow.h"
#include "game/ai/combat/combatbehaviorrangedbow.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc;

CombatBehaviorTreeBow::CombatBehaviorTreeBow() : CombatBehaviorTree("Bow") {}

void CombatBehaviorTreeBow::Initialize() {
    CreateTree(
        AddNode("Bow Context",
            CreateContext<CombatBehaviorContextBow>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddNode("Bow Attack Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Bow Attack Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddRandomNode("Bow Attack",
                        CreateExpression(CombatAIFormulas::CalcRangedBowAttackChance, Attacker),
                        CreateObject<CombatBehaviorBowAttack>()),
                    AddNode("Bow Attack Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                ]
            ]
        ]);
}

CombatBehaviorTreeBow BowTree;

bool CombatBehaviorContextBow::CheckRange() const {
    if (spAimController)
        return spAimController->CheckRange();
    return true;
}

bool CombatBehaviorContextBow::CheckAim() const {
    if (spAimController)
        return spAimController->CheckAim(fCombatRangedBowProjectileFiringArc.Float());
    return true;
}
