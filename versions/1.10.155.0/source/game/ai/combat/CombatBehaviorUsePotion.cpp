#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviorusepotion.h"
#include "game/ai/combat/combatbehaviorusepotion.local.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatMagicUsePotionWaitTime;

CombatBehaviorTreeUsePotion::CombatBehaviorTreeUsePotion() : CombatBehaviorTree("UsePotion") {}

void CombatBehaviorTreeUsePotion::Initialize() {
    CreateTree(
        AddNode("Use Potion Context",
            CreateContext<CombatBehaviorContextUsePotion>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddNode("Use Potion Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Use Potion Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddNode("Use Potion Sequence", CreateObject<CombatBehaviorSequence>())[
                        AddNode("Use Potion", CreateObject<CombatBehaviorUsePotion>()),
                        AddNode("Use Potion Wait", CreateObject<CombatBehaviorIdle>(fCombatMagicUsePotionWaitTime.Float()))
                    ],
                    AddNode("Use Potion Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                ]
            ]
        ]);
}

CombatBehaviorTreeUsePotion UsePotionTree;
