#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatbehaviorblock.h"
#include "game/ai/combat/combatbehaviorblock.local.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

CombatBehaviorTreeBlock::CombatBehaviorTreeBlock() : CombatBehaviorTree("Block") {}

void CombatBehaviorTreeBlock::Initialize() {
    CreateTree(
        AddNode("Block Context",
            CreateContext<CombatBehaviorContextBlock>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem),
                CombatBehaviorContextMelee::BASH_ATTACK))[
            AddValueNode("Block/Parry Selector",
                CreateExpression<CombatBehaviorContextBlock>(&CombatBehaviorContextBlock::CheckShouldParry),
                CreateObject<CombatBehaviorChildSelector<IndexChildSelector>>())[
                AddNode("Block Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Block Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddRandomNode("Block Attack",
                            CreateExpression(CombatAIFormulas::CalcBlockAttackChance, Attacker),
                            CreateObject<CombatBehaviorBlockAttack>())[
                            AddRandomNode("Bash",
                                CreateExpression(CombatAIFormulas::CalcBashChance, Attacker, Target),
                                CreateObject<CombatBehaviorBash>())
                        ],
                        AddRandomNode("Offensive Bash",
                            CreateExpression(CombatAIFormulas::CalcOffensiveBashChance, Attacker, Target),
                            CreateObject<CombatBehaviorBash>()),
                        AddRandomNode("Block",
                            CreateExpression(CombatAIFormulas::CalcBlockChance, Attacker),
                            CreateObject<CombatBehaviorBlock>())[
                            AddRandomNode("Bash",
                                CreateExpression(CombatAIFormulas::CalcBashChance, Attacker, Target),
                                CreateObject<CombatBehaviorBash>())
                        ],
                        AddRandomNode("Block Threat",
                            CreateExpression(CombatAIFormulas::CalcBlockThreatChance, Attacker),
                            CreateObject<CombatBehaviorBlockThreat>()),
                        AddNode("Block Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                    ]
                ],
                AddNode("Parry Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Parry Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddRandomNode("Parry",
                            CreateExpression(CombatAIFormulas::CalcParryChance, Attacker),
                            CreateObject<CombatBehaviorParry>()),
                        AddNode("Parry Idle", CreateObject<CombatBehaviorIdle>(0.1f))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeBlock BlockTree;

bool CombatBehaviorContextBlock::CheckShouldParry() const {
    return !Item.QObject() || Item.QObject()->GetFormTypeAsChar() == 43;
}

void CombatBehaviorBlockAttack::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    BlockTimer.SaveGame(apSaveGameBuffer);
    BashTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorBlockAttack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    BlockTimer.LoadGame(apLoadGameBuffer);
    BashTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorBlockThreat::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CooldownTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorBlockThreat::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    UpdateTimer.LoadGame(apLoadGameBuffer);
    CooldownTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorBlock::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    BlockTimer.SaveGame(apSaveGameBuffer);
    BashTimer.SaveGame(apSaveGameBuffer);
    CheckDistanceTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorBlock::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    BlockTimer.LoadGame(apLoadGameBuffer);
    BashTimer.LoadGame(apLoadGameBuffer);
    CheckDistanceTimer.LoadGame(apLoadGameBuffer);
}
