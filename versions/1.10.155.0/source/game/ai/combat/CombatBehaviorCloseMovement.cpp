#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatbehaviorclosemovement.h"
#include "game/ai/combat/combatbehaviorclosemovement.local.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"

CombatBehaviorTreeCloseMovement::CombatBehaviorTreeCloseMovement() : CombatBehaviorTree("CloseMovement") {}

void CombatBehaviorTreeCloseMovement::Initialize() {
    CreateTree(
        AddNode("Close Movement Context", CreateContext<CombatBehaviorContextCloseMovement>())[
            AddNode("Movement Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Movement Selector", CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector>>())[
                    AddValueNode("Out of Range Movement Selector",
                        CreateExpression<CombatBehaviorContextCloseMovement>(&CombatBehaviorContextCloseMovement::CheckOutOfRange),
                        CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddConditionalSelectorNode("Fallback To Ranged",
                            CreateExpression<CombatBehaviorContextCloseMovement>(&CombatBehaviorContextCloseMovement::CheckShouldFallbackToRanged),
                            CreateObject<CombatBehaviorFallbackToRanged>()),
                        AddNode("Advance", CreateObject<CombatBehaviorAdvance>()),
                        AddNode("Surround", CreateObject<CombatBehaviorSurround>()),
                        AddRandomNode("Circle Distant",
                            CreateExpression(CombatAIFormulas::CalcCircleDistantChance, Attacker),
                            CreateObject<CombatBehaviorCircleDistant>()),
                        AddNode("Close Movement Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f))
                    ],
                    AddValueNode("Out of Position Movement Selector",
                        CreateExpression<CombatBehaviorContextCloseMovement>(&CombatBehaviorContextCloseMovement::CheckOutOfPosition),
                        CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Reposition", CreateObject<CombatBehaviorReposition>()),
                        AddNode("Surround", CreateObject<CombatBehaviorSurround>()),
                        AddNode("Close Movement Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f))
                    ],
                    AddValueNode("In Range Movement Selector", 1, CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Fallback/Circle Selector", CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector>>())[
                            AddValueNodeF("Fallback",
                                CreateExpression(CombatAIFormulas::CalcFallbackChance, Attacker),
                                CreateObject<CombatBehaviorFallback>()),
                            AddValueNodeF("Circle",
                                CreateExpression(CombatAIFormulas::CalcCircleChance, Attacker),
                                CreateObject<CombatBehaviorCircle>())
                        ],
                        AddRandomNode("Backoff",
                            CreateExpression(CombatAIFormulas::CalcBackoffChance),
                            CreateObject<CombatBehaviorBackoff>()),
                        AddNode("Close Movement Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeCloseMovement CloseMovementTree;

void CombatBehaviorContextCloseMovement::SetTargetLocation(CombatTargetLocation *apTargetLocation) {
    spTargetLocation = apTargetLocation;
}

void CombatBehaviorCircleDistant::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}
