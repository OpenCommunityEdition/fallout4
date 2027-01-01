#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormagic.h"
#include "game/ai/combat/combatbehaviormagic.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magiccaster.h"

CombatBehaviorTreeMagic::CombatBehaviorTreeMagic() : CombatBehaviorTree("Magic") {}

void CombatBehaviorTreeMagic::Initialize() {
    CreateTree(
        AddNode("Magic Context",
            CreateContext<CombatBehaviorContextMagic>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddValueNode("Casting Type Selector",
                CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::GetCastingType),
                CreateObject<CombatBehaviorChildSelector<ValueChildSelector>>())[
                AddValueNode("Cast Immediate Repeat", MagicSystem::FIRE_AND_FORGET, CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Cast Immediate Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddRandomNode("Prepare Dual Cast Immediate",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcDualCastMagicChance),
                            CreateObject<CombatBehaviorPrepareDualCast>())[
                            AddNode("Dual Cast Immediate Spell", CreateObject<CombatBehaviorCastImmediateSpell>(true))
                        ],
                        AddRandomNode("Cast Immediate Spell",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcCastMagicChance),
                            CreateObject<CombatBehaviorCastImmediateSpell>()),
                        AddNode("Cast Immediate Spell Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                    ]
                ],
                AddValueNode("Cast Concentration Repeat", MagicSystem::CONCENTRATION, CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Cast Concentration Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddRandomNode("Prepare Dual Cast Concentration",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcDualCastMagicChance),
                            CreateObject<CombatBehaviorPrepareDualCast>())[
                            AddNode("Dual Cast Concentration Spell", CreateObject<CombatBehaviorCastConcentrationSpell>(true))
                        ],
                        AddRandomNode("Cast Concentration Spell",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcCastMagicChance),
                            CreateObject<CombatBehaviorCastConcentrationSpell>()),
                        AddNode("Cast Concentration Spell Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeMagic MagicTree;

bool CombatBehaviorContextMagic::CheckReady() const {
    return pMagicCaster->QMagicCasterState() == MagicCaster::READY;
}

bool CombatBehaviorContextMagic::CheckFinished() const {
    return pMagicCaster->QMagicCasterState() == MagicCaster::NO_SPELL;
}

bool CombatBehaviorContextMagic::CheckCasting() const {
    return pMagicCaster->QMagicCasterState() != MagicCaster::NO_SPELL;
}

bool CombatBehaviorContextMagic::CheckStopCast() const {
    return spCaster->CheckStopCast(CombatBehaviorController::QCurrentThread()->QController()->QCombatController());
}

bool CombatBehaviorContextMagic::CheckRange() const {
    if (spAimController)
        return spAimController->CheckRange();
    return true;
}

float CombatBehaviorContextMagic::CalcMagicHoldTime() const {
    return spCaster->CalcMagicHoldTime(CombatBehaviorController::QCurrentThread()->QController()->QCombatController());
}
